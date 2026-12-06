"use strict";

// Read-only exploration: predicate filtering, ordered scans, table listing.

const { ERR, fail, parseInteger } = require("./parser");
const { rankedIds } = require("./ranking");

const FILTER_OPS = ["eq", "ne", "lt", "le", "gt", "ge"];

function matchOp(value, op, target) {
  if (op === "eq") {
    return value === target;
  }
  if (op === "ne") {
    return value !== target;
  }
  if (op === "lt") {
    return value < target;
  }
  if (op === "le") {
    return value <= target;
  }
  if (op === "gt") {
    return value > target;
  }
  if (op === "ge") {
    return value >= target;
  }
  return false;
}

function printRow(rid, values) {
  let line = "ROW " + String(rid);
  for (let i = 0; i < values.length; i += 1) {
    line += " " + String(values[i]);
  }
  console.log(line);
}

function filterIds(table, idx, op, target) {
  const matched = [];
  const ids = table.rowIds();
  for (let i = 0; i < ids.length; i += 1) {
    const rid = ids[i];
    const value = table.values(rid)[idx];
    if (matchOp(value, op, target)) {
      matched.push(rid);
    }
  }
  return matched;
}

function handleFilter(store, hist, args) {
  if (args.length !== 4) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const idx = table.colIndex(args[1]);
  if (idx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  if (!FILTER_OPS.includes(args[2])) {
    fail(ERR.BAD_OP);
    return;
  }
  const target = parseInteger(args[3]);
  if (target === null) {
    fail(ERR.BAD_INT);
    return;
  }
  const ids = filterIds(table, idx, args[2], target);
  let count = 0;
  for (let i = 0; i < ids.length; i += 1) {
    printRow(ids[i], table.values(ids[i]));
    count += 1;
  }
  console.log("END " + String(count));
}

function handleSort(store, hist, args) {
  if (args.length !== 4) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const idx = table.colIndex(args[1]);
  if (idx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  if (args[2] !== "asc" && args[2] !== "desc") {
    fail(ERR.BAD_ARG);
    return;
  }
  const limit = parseInteger(args[3]);
  if (limit === null || limit < 0) {
    fail(ERR.BAD_ARG);
    return;
  }
  const ids = rankedIds(table, idx, args[2] === "desc");
  let count = 0;
  for (let i = 0; i < ids.length; i += 1) {
    if (count >= limit) {
      break;
    }
    printRow(ids[i], table.values(ids[i]));
    count += 1;
  }
  console.log("END " + String(count));
}

function handleTables(store, hist, args) {
  if (args.length !== 0) {
    fail(ERR.SYNTAX);
    return;
  }
  const names = store.tableNames();
  for (let i = 0; i < names.length; i += 1) {
    const table = store.table(names[i]);
    console.log("TABLE " + table.name + " " + String(table.rowCount()) + " " + String(table.cols.length));
  }
  console.log("END " + String(names.length));
}

module.exports = { FILTER_OPS, matchOp, printRow, filterIds, handleFilter, handleSort, handleTables };
