"use strict";

const MIN_CELL = -1000000000;
const MAX_CELL = 1000000000;
const MIN_COLS = 1;
const MAX_COLS = 8;
const MAX_ROWS = 10000;

function createDataset(ident, ncols) {
  return { ident, ncols, rows: Object.create(null) };
}

function rowCount(dataset) {
  return Object.keys(dataset.rows).length;
}

function hasRow(dataset, rowId) {
  return Object.prototype.hasOwnProperty.call(dataset.rows, rowId);
}

function getRow(dataset, rowId) {
  return hasRow(dataset, rowId) ? dataset.rows[rowId] : undefined;
}

function putRow(dataset, rowId, values) {
  dataset.rows[rowId] = values.slice();
}

function deleteRow(dataset, rowId) {
  delete dataset.rows[rowId];
}

function cellInRange(value) {
  return value >= MIN_CELL && value <= MAX_CELL;
}

function sameValues(left, right) {
  if (left.length !== right.length) return false;
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) return false;
  }
  return true;
}

function encodeRow(values) {
  return values.join(",");
}

function orderedIds(dataset) {
  return Object.keys(dataset.rows).sort();
}

module.exports = {
  MIN_CELL,
  MAX_CELL,
  MIN_COLS,
  MAX_COLS,
  MAX_ROWS,
  createDataset,
  rowCount,
  hasRow,
  getRow,
  putRow,
  deleteRow,
  cellInRange,
  sameValues,
  encodeRow,
  orderedIds,
};
