"use strict";

const CAPACITY = 500;

class Dataset {
  constructor(capacity) {
    this.capacity = capacity === undefined ? CAPACITY : capacity;
    this.records = new Map();
    this.version = 0;
  }

  count() {
    return this.records.size;
  }

  has(ident) {
    return this.records.has(ident);
  }

  get(ident) {
    return this.records.get(ident);
  }

  rawPut(ident, value) {
    this.records.set(ident, value);
  }

  rawRemove(ident) {
    this.records.delete(ident);
  }

  canInsert(extra) {
    return this.records.size + extra <= this.capacity;
  }

  touch() {
    this.version += 1;
    return this.version;
  }

  ids() {
    return Array.from(this.records.keys());
  }

  values() {
    const out = [];
    this.records.forEach((value) => {
      out.push(value);
    });
    return out;
  }

  pairs() {
    const out = [];
    this.records.forEach((value, ident) => {
      out.push([ident, value]);
    });
    return out;
  }

  snapshot() {
    const copy = new Map();
    this.records.forEach((value, ident) => {
      copy.set(ident, value);
    });
    return copy;
  }
}

module.exports = { CAPACITY, Dataset };
