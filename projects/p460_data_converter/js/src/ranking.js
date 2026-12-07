"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function compareCells(rawA, rawB, ctype, desc) {
  const nullA = rawA === "NULL";
  const nullB = rawB === "NULL";
  if (nullA || nullB) {
    if (nullA && nullB) {
      return 0;
    }
    return nullA ? 1 : -1;
  }
  let less;
  if (ctype === "str") {
    if (rawA === rawB) {
      return 0;
    }
    less = rawA < rawB;
  } else {
    const valA = Number(rawA);
    const valB = Number(rawB);
    if (valA === valB) {
      return 0;
    }
    less = valA < valB;
  }
  if (desc) {
    less = !less;
  }
  return less ? -1 : 1;
}

function orderRows(ds, cidx, desc) {
  const ctype = ds.cols[cidx].type;
  const indices = [];
  for (let idx = 0; idx < ds.rows.length; idx += 1) {
    indices.push(idx);
  }
  indices.sort((left, right) => {
    const res = compareCells(ds.rows[left].cells[cidx], ds.rows[right].cells[cidx], ctype, desc);
    if (res !== 0) {
      return res;
    }
    return left - right;
  });
  return indices;
}

function parseOrder(tok) {
  if (tok === "asc") {
    return false;
  }
  if (tok === "desc") {
    return true;
  }
  return null;
}

function joinIndices(indices) {
  if (indices.length === 0) {
    return "-";
  }
  return indices.join(",");
}

function cmdSort(state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const cname = args[1];
  const order = args[2];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  const cidx = store.findCol(ds, cname);
  if (cidx < 0) {
    return "ERR NO_COL";
  }
  const desc = parseOrder(order);
  if (desc === null) {
    return "ERR BAD_ARG";
  }
  const indices = orderRows(ds, cidx, desc);
  history.push(state);
  ds.rows = indices.map((idx) => ds.rows[idx]);
  return "OK SORT " + name + " " + cname + " " + order + " " + joinIndices(indices);
}

function cmdTop(state, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const cname = args[1];
  const ktok = args[2];
  const order = args[3];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const limit = parser.parseIndex(ktok);
  if (limit === null) {
    return "ERR BAD_ARG";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  const cidx = store.findCol(ds, cname);
  if (cidx < 0) {
    return "ERR NO_COL";
  }
  const desc = parseOrder(order);
  if (desc === null) {
    return "ERR BAD_ARG";
  }
  const picked = orderRows(ds, cidx, desc).slice(0, limit);
  return "OK TOP " + name + " " + cname + " " + limit + " " + picked.length + " " + joinIndices(picked);
}

module.exports = { compareCells, orderRows, parseOrder, joinIndices, cmdSort, cmdTop };
