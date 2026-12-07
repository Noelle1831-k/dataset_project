"use strict";

const MAX_SERIES = 512;
const MAX_POINTS = 4096;

class Series {
  constructor(ident, name, values) {
    this.id = ident;
    this.name = name;
    this.values = values.slice();
  }

  length() {
    return this.values.length;
  }

  latest() {
    return this.values[this.values.length - 1];
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  find(ident) {
    return this.items.get(ident);
  }

  create(ident, name, values) {
    if (this.items.has(ident) || this.items.size >= MAX_SERIES) {
      return null;
    }
    const series = new Series(ident, name, values);
    this.items.set(ident, series);
    return series;
  }

  detach(ident) {
    const series = this.items.get(ident);
    if (series === undefined) {
      return null;
    }
    this.items.delete(ident);
    return series;
  }

  restore(series) {
    if (this.items.size >= MAX_SERIES || this.items.has(series.id)) {
      return false;
    }
    this.items.set(series.id, series);
    return true;
  }

  totalPoints() {
    let total = 0;
    for (const series of this.items.values()) {
      total += series.length();
    }
    return total;
  }

  ordered() {
    return Array.from(this.items.values()).sort((left, right) => left.id - right.id);
  }
}

module.exports = { MAX_SERIES, MAX_POINTS, Series, Store };
