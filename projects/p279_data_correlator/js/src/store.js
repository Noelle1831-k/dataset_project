"use strict";

const MAX_DATASETS = 128;
const MAX_POINTS = 512;

class Dataset {
  constructor(dsId, name) {
    this.dsId = dsId;
    this.name = name;
    this.xs = [];
    this.ys = [];
  }

  size() {
    return this.xs.length;
  }

  append(x, y) {
    this.xs.push(x);
    this.ys.push(y);
  }

  removeLast() {
    if (this.xs.length > 0) {
      this.xs.pop();
      this.ys.pop();
    }
  }

  insert(idx, x, y) {
    this.xs.splice(idx, 0, x);
    this.ys.splice(idx, 0, y);
  }

  removeAt(idx) {
    if (idx < 0 || idx >= this.xs.length) {
      return null;
    }
    const x = this.xs[idx];
    const y = this.ys[idx];
    this.xs.splice(idx, 1);
    this.ys.splice(idx, 1);
    return { x, y };
  }
}

class Store {
  constructor() {
    this.data = new Map();
  }

  count() {
    return this.data.size;
  }

  atLimit() {
    return this.data.size >= MAX_DATASETS;
  }

  get(dsId) {
    if (!this.data.has(dsId)) {
      return null;
    }
    return this.data.get(dsId);
  }

  create(dsId, name) {
    const item = new Dataset(dsId, name);
    this.data.set(dsId, item);
    return item;
  }

  drop(dsId) {
    this.data.delete(dsId);
  }

  sortedIds() {
    const ids = Array.from(this.data.keys());
    ids.sort(function cmp(a, b) {
      if (a < b) {
        return -1;
      }
      if (a > b) {
        return 1;
      }
      return 0;
    });
    return ids;
  }
}

module.exports = { MAX_DATASETS, MAX_POINTS, Dataset, Store };
