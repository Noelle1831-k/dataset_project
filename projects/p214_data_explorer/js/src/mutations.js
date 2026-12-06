"use strict";

// State transitions for datasets: create, insert, update, delete.

const { ERR, fail, validName, parseInteger, parseCols } = require("./parser");
const { MAX_TABLES, Table } = require("./store");

function handleCreate(store, hist, args) {
  if (args.length !== 2) {
    fail(ERR.SYNTAX);
    return;
  }
  const name = args[0];
  if (!validName(name)) {
    fail(ERR.BAD_NAME);
    return;
  }
  const parsed = parseCols(args[1]);
  if (parsed.error !== null) {
    fail(parsed.error);
    return;
  }
  if (store.table(name) !== null) {
    fail(ERR.TABLE_EXISTS);
    return;
  }
  if (store.tableCount() >= MAX_TABLES) {
    fail(ERR.TABLE_LIMIT);
    return;
  }
  hist.record(store, "CREATE " + name);
  store.addTable(new Table(name, parsed.names));
  console.log("OK CREATED " + name + " " + String(parsed.names.length));
}

function handleInsert(store, hist, args) {
  if (args.length !== 3) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const rid = parseInteger(args[1]);
  if (rid === null || rid < 0) {
    fail(ERR.BAD_INT);
    return;
  }
  const cells = args[2].split(",");
  if (cells.length !== table.cols.length) {
    fail(ERR.ARITY);
    return;
  }
  const values = [];
  for (let i = 0; i < cells.length; i += 1) {
    const value = parseInteger(cells[i]);
    if (value === null) {
      fail(ERR.BAD_INT);
      return;
    }
    values.push(value);
  }
  if (table.hasRow(rid)) {
    fail(ERR.ROW_EXISTS);
    return;
  }
  hist.record(store, "INSERT " + table.name);
  table.addRow(rid, values);
  console.log("OK INSERTED " + table.name + " " + String(rid));
}

function handleUpdate(store, hist, args) {
  if (args.length !== 4) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const rid = parseInteger(args[1]);
  if (rid === null || rid < 0) {
    fail(ERR.BAD_INT);
    return;
  }
  if (!table.hasRow(rid)) {
    fail(ERR.NO_ROW);
    return;
  }
  const idx = table.colIndex(args[2]);
  if (idx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  const value = parseInteger(args[3]);
  if (value === null) {
    fail(ERR.BAD_INT);
    return;
  }
  hist.record(store, "UPDATE " + table.name);
  table.values(rid)[idx] = value;
  console.log("OK UPDATED " + table.name + " " + String(rid));
}

function handleDelete(store, hist, args) {
  if (args.length !== 2) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const rid = parseInteger(args[1]);
  if (rid === null || rid < 0) {
    fail(ERR.BAD_INT);
    return;
  }
  if (!table.hasRow(rid)) {
    fail(ERR.NO_ROW);
    return;
  }
  hist.record(store, "DELETE " + table.name);
  table.removeRow(rid);
  console.log("OK DELETED " + table.name + " " + String(rid));
}

module.exports = { handleCreate, handleInsert, handleUpdate, handleDelete };
