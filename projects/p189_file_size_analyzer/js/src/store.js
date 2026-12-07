"use strict";

const { extOf } = require("./parser");

const DEFAULT_CAPACITY = 100000;

class Store {
  constructor() {
    this.records = new Map();
    this.capacity = DEFAULT_CAPACITY;
    this.order = 0;
  }

  count() {
    return this.records.size;
  }

  has(fid) {
    return this.records.has(fid);
  }

  get(fid) {
    if (!this.records.has(fid)) {
      return null;
    }
    return this.records.get(fid);
  }

  isFull() {
    return this.records.size >= this.capacity;
  }

  insert(fid, size, path) {
    if (this.records.has(fid)) {
      return false;
    }
    if (this.isFull()) {
      return false;
    }
    this.order += 1;
    this.records.set(fid, { id: fid, size: size, path: path, ext: extOf(path), seq: this.order });
    return true;
  }

  restore(fid, size, path) {
    if (this.records.has(fid)) {
      return false;
    }
    this.order += 1;
    this.records.set(fid, { id: fid, size: size, path: path, ext: extOf(path), seq: this.order });
    return true;
  }

  remove(fid) {
    const record = this.get(fid);
    if (record === null) {
      return null;
    }
    this.records.delete(fid);
    return record;
  }

  updateSize(fid, size) {
    const record = this.get(fid);
    if (record === null) {
      return null;
    }
    const previous = record.size;
    record.size = size;
    return previous;
  }

  setCapacity(capacity) {
    this.capacity = capacity;
  }

  totalBytes() {
    let total = 0;
    for (const record of this.records.values()) {
      total += record.size;
    }
    return total;
  }

  allRecords() {
    return Array.from(this.records.values());
  }

  sizes() {
    const values = [];
    for (const record of this.records.values()) {
      values.push(record.size);
    }
    return values;
  }
}

module.exports = { Store, DEFAULT_CAPACITY };
