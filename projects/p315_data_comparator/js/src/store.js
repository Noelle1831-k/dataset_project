"use strict";

class Dataset {
  constructor(name, cols) {
    this.name = name;
    this.cols = cols;
    this.rows = Object.create(null);
  }
}

class Store {
  constructor() {
    this.sets = Object.create(null);
    this.seq = 0;
  }

  nextSeq() {
    this.seq += 1;
    return this.seq;
  }
}

function newStore() {
  return new Store();
}

function getSet(store, name) {
  if (!Object.prototype.hasOwnProperty.call(store.sets, name)) {
    return null;
  }
  return store.sets[name];
}

function hasSet(store, name) {
  return Object.prototype.hasOwnProperty.call(store.sets, name);
}

function createSet(store, name, cols) {
  const ds = new Dataset(name, cols);
  store.sets[name] = ds;
  return ds;
}

function setNames(store) {
  return Object.keys(store.sets).sort();
}

function getRow(ds, rowId) {
  const key = String(rowId);
  if (!Object.prototype.hasOwnProperty.call(ds.rows, key)) {
    return null;
  }
  return ds.rows[key];
}

function addRow(ds, rowId, values) {
  ds.rows[String(rowId)] = values.slice();
}

function setCell(ds, rowId, col, val) {
  ds.rows[String(rowId)][col - 1] = val;
}

function delRow(ds, rowId) {
  const key = String(rowId);
  if (!Object.prototype.hasOwnProperty.call(ds.rows, key)) {
    return false;
  }
  delete ds.rows[key];
  return true;
}

function rowIds(ds) {
  return Object.keys(ds.rows).map(Number).sort((x, y) => x - y);
}

function rowCount(ds) {
  return Object.keys(ds.rows).length;
}

function cloneStore(store) {
  const copy = new Store();
  copy.seq = store.seq;
  for (const name of Object.keys(store.sets)) {
    const ds = store.sets[name];
    const dup = new Dataset(ds.name, ds.cols);
    for (const rid of Object.keys(ds.rows)) {
      dup.rows[rid] = ds.rows[rid].slice();
    }
    copy.sets[name] = dup;
  }
  return copy;
}

module.exports = {
  Dataset, Store, newStore, getSet, hasSet, createSet, setNames,
  getRow, addRow, setCell, delRow, rowIds, rowCount, cloneStore,
};
