"use strict";

const parser = require("./parser");
const query = require("./query");

function compareRows(left, right) {
  if (left[1] < right[1]) {
    return -1;
  }
  if (left[1] > right[1]) {
    return 1;
  }
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  return 0;
}

function sortedRows(store, maxTotal, limit) {
  const rows = query.filterByLimit(store, maxTotal);
  rows.sort(compareRows);
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function cmdRank(store, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const maxTotal = parser.parseNonneg(args[0]);
  const limit = parser.parseNonneg(args[1]);
  if (maxTotal === null || limit === null) {
    return "ERR ARG";
  }
  const rows = sortedRows(store, maxTotal, limit);
  if (rows.length === 0) {
    return "OK RANK 0";
  }
  const parts = ["OK RANK " + rows.length];
  let index = 0;
  while (index < rows.length) {
    parts.push(rows[index][0] + ":" + rows[index][1]);
    index += 1;
  }
  return parts.join(" ");
}

module.exports = { compareRows, sortedRows, cmdRank };
