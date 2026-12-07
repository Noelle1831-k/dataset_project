"use strict";

const MAX_DS = 16;
const MAX_COLS = 8;
const MAX_ROWS = 256;
const MAX_HISTORY = 16;

function newStore() {
  return { datasets: {}, history: [] };
}

function findDs(store, name) {
  if (Object.prototype.hasOwnProperty.call(store.datasets, name)) {
    return store.datasets[name];
  }
  return null;
}

function countDs(store) {
  return Object.keys(store.datasets).length;
}

function createDs(store, name, fmt) {
  const ds = { name: name, fmt: fmt, cols: [], rows: [] };
  store.datasets[name] = ds;
  return ds;
}

function findCol(ds, cname) {
  for (let idx = 0; idx < ds.cols.length; idx += 1) {
    if (ds.cols[idx].name === cname) {
      return idx;
    }
  }
  return -1;
}

function addCol(ds, cname, ctype) {
  const col = { name: cname, type: ctype };
  ds.cols.push(col);
  return col;
}

function addRow(ds, cells) {
  ds.rows.push({ cells: cells.slice() });
  return ds.rows.length - 1;
}

function getCell(ds, ridx, cidx) {
  return ds.rows[ridx].cells[cidx];
}

function setCell(ds, ridx, cidx, value) {
  ds.rows[ridx].cells[cidx] = value;
}

function deleteRow(ds, ridx) {
  ds.rows.splice(ridx, 1);
  return ds.rows.length;
}

function cloneDs(ds) {
  const cols = ds.cols.map((col) => ({ name: col.name, type: col.type }));
  const rows = ds.rows.map((row) => ({ cells: row.cells.slice() }));
  return { name: ds.name, fmt: ds.fmt, cols: cols, rows: rows };
}

function cloneStore(store) {
  const copy = newStore();
  for (const name of Object.keys(store.datasets)) {
    copy.datasets[name] = cloneDs(store.datasets[name]);
  }
  return copy;
}

module.exports = {
  MAX_DS,
  MAX_COLS,
  MAX_ROWS,
  MAX_HISTORY,
  newStore,
  findDs,
  countDs,
  createDs,
  findCol,
  addCol,
  addRow,
  getCell,
  setCell,
  deleteRow,
  cloneDs,
  cloneStore,
};
