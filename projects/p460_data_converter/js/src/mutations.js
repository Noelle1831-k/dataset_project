"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function cmdDs(state, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const fmt = args[1];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  if (!parser.validFormat(fmt)) {
    return "ERR BAD_FORMAT";
  }
  if (store.findDs(state, name) !== null) {
    return "ERR EXISTS";
  }
  if (store.countDs(state) >= store.MAX_DS) {
    return "ERR LIMIT";
  }
  history.push(state);
  store.createDs(state, name, fmt);
  return "OK DS " + name + " " + fmt;
}

function cmdCol(state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const cname = args[1];
  const ctype = args[2];
  if (!parser.validName(name) || !parser.validName(cname)) {
    return "ERR BAD_NAME";
  }
  if (!parser.validType(ctype)) {
    return "ERR BAD_TYPE";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  if (store.findCol(ds, cname) >= 0) {
    return "ERR DUP_COL";
  }
  if (ds.cols.length >= store.MAX_COLS) {
    return "ERR LIMIT";
  }
  history.push(state);
  store.addCol(ds, cname, ctype);
  return "OK COL " + name + " " + cname + " " + ctype + " " + ds.cols.length;
}

function cmdRow(state, args) {
  if (args.length < 1) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  if (ds.cols.length === 0) {
    return "ERR EMPTY";
  }
  if (args.length - 1 !== ds.cols.length) {
    return "ERR ARITY";
  }
  const cells = [];
  for (let idx = 0; idx < ds.cols.length; idx += 1) {
    const value = parser.coerceCell(args[idx + 1], ds.cols[idx].type);
    if (value === null) {
      return "ERR BAD_VALUE";
    }
    cells.push(value);
  }
  if (ds.rows.length >= store.MAX_ROWS) {
    return "ERR LIMIT";
  }
  history.push(state);
  const ridx = store.addRow(ds, cells);
  return "OK ROW " + name + " " + ridx;
}

function cmdSet(state, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const cname = args[2];
  const raw = args[3];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ridx = parser.parseIndex(args[1]);
  if (ridx === null) {
    return "ERR SYNTAX";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  const cidx = store.findCol(ds, cname);
  if (cidx < 0) {
    return "ERR NO_COL";
  }
  if (ridx >= ds.rows.length) {
    return "ERR NO_ROW";
  }
  const value = parser.coerceCell(raw, ds.cols[cidx].type);
  if (value === null) {
    return "ERR BAD_VALUE";
  }
  history.push(state);
  store.setCell(ds, ridx, cidx, value);
  return "OK SET " + name + " " + ridx + " " + cname;
}

function cmdDelrow(state, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ridx = parser.parseIndex(args[1]);
  if (ridx === null) {
    return "ERR SYNTAX";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  if (ridx >= ds.rows.length) {
    return "ERR NO_ROW";
  }
  history.push(state);
  const left = store.deleteRow(ds, ridx);
  return "OK DELROW " + name + " " + ridx + " " + left;
}

module.exports = { cmdDs, cmdCol, cmdRow, cmdSet, cmdDelrow };
