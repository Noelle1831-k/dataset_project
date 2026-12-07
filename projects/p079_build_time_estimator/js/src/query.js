"use strict";

const analytics = require("./analytics");
const storeModule = require("./store");

function elapsedRows(store) {
  const rows = [];
  for (const item of storeModule.items(store)) {
    rows.push([item.id, analytics.metrics(item).elapsed]);
  }
  return rows;
}

function filterByLimit(store, maxTotal) {
  const rows = [];
  for (const pair of elapsedRows(store)) {
    if (pair[1] <= maxTotal) {
      rows.push(pair);
    }
  }
  return rows;
}

function countAbove(store, maxTotal) {
  let total = 0;
  for (const pair of elapsedRows(store)) {
    if (pair[1] > maxTotal) {
      total += 1;
    }
  }
  return total;
}

function idsInBand(store, low, high) {
  const chosen = [];
  for (const pair of elapsedRows(store)) {
    if (pair[1] < low || pair[1] > high) {
      continue;
    }
    chosen.push(pair[0]);
  }
  return chosen;
}

module.exports = { elapsedRows, filterByLimit, countAbove, idsInBand };
