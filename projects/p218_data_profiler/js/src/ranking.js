"use strict";

const { parseInteger } = require("./parser");
const MAX_LIMIT = 4096;

function eligibleRows(store) {
  const rows = [];
  for (const row of store.all()) {
    if (row.score >= 0) {
      rows.push(row);
    }
  }
  return rows;
}

function compareRows(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return left.id - right.id;
}

function orderRows(rows) {
  const ordered = rows.slice();
  ordered.sort(compareRows);
  return ordered;
}

function limitedRows(ordered, limit) {
  if (limit >= ordered.length) {
    return ordered;
  }
  const result = [];
  let index = 0;
  while (index < limit) {
    result.push(ordered[index]);
    index += 1;
  }
  return result;
}

function rankRows(store, limit) {
  const ordered = orderRows(eligibleRows(store));
  return limitedRows(ordered, limit);
}

function parseLimit(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_LIMIT) {
    return null;
  }
  return value;
}

module.exports = {
  MAX_LIMIT, eligibleRows, compareRows, orderRows,
  limitedRows, rankRows, parseLimit
};
