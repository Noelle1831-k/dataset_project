"use strict";

class FileStore {
  constructor() {
    this.files = [];
    this.index = new Map();
  }

  find(id) {
    const slot = this.index.get(id);
    if (slot === undefined) {
      return null;
    }
    return this.files[slot];
  }

  insert(record) {
    if (this.index.has(record.id)) {
      return false;
    }
    const slot = this.files.length;
    this.files.push(Object.assign({}, record));
    this.index.set(record.id, slot);
    return true;
  }

  remove(id) {
    const slot = this.index.get(id);
    if (slot === undefined) {
      return null;
    }
    this.index.delete(id);
    const removed = this.files[slot];
    const last = this.files.pop();
    if (slot < this.files.length) {
      this.files[slot] = last;
      this.index.set(last.id, slot);
    }
    return removed;
  }

  replace(record) {
    const slot = this.index.get(record.id);
    if (slot === undefined) {
      return false;
    }
    this.files[slot] = Object.assign({}, record);
    return true;
  }

  all() {
    return this.files;
  }

  count() {
    return this.files.length;
  }

  clear() {
    this.files = [];
    this.index = new Map();
  }
}

module.exports = { FileStore };
