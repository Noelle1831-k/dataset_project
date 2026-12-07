"use strict";

const { MAX_DATASETS } = require("./parser");

class Dataset {
  constructor(id) {
    this.dsId = id;
    this.tokens = [];
  }

  total() {
    return this.tokens.length;
  }

  tokenCounts() {
    const counts = new Map();
    for (const token of this.tokens) {
      counts.set(token, (counts.get(token) || 0) + 1);
    }
    return counts;
  }

  copyTokens() {
    return this.tokens.slice();
  }
}

class Store {
  constructor() {
    this.data = new Map();
  }

  get(dsId) {
    return this.data.get(dsId);
  }

  count() {
    return this.data.size;
  }

  sortedIds() {
    return Array.from(this.data.keys()).sort((left, right) => {
      if (left < right) {
        return -1;
      }
      if (left > right) {
        return 1;
      }
      return 0;
    });
  }

  canCreate() {
    return this.data.size < MAX_DATASETS;
  }

  create(dsId) {
    if (!this.canCreate()) {
      return undefined;
    }
    const dataset = new Dataset(dsId);
    this.data.set(dsId, dataset);
    return dataset;
  }

  remove(dsId) {
    const dataset = this.data.get(dsId);
    if (dataset === undefined) {
      return undefined;
    }
    this.data.delete(dsId);
    return dataset;
  }
}

module.exports = { Dataset, Store };
