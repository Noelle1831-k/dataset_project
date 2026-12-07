"use strict";

const DEPTH = 100;

class Journal {
  constructor() {
    this.records = [];
  }

  push(id, existed, old) {
    if (this.records.length >= DEPTH) {
      this.records.shift();
    }
    this.records.push({ id, existed, old });
  }

  depth() {
    return this.records.length;
  }

  clear() {
    this.records = [];
  }

  undo(store) {
    if (this.records.length === 0) {
      return null;
    }
    const record = this.records.pop();
    const id = record.id;
    if (!record.existed) {
      store.remove(id);
      return id;
    }
    if (record.old === null) {
      return null;
    }
    const snapshot = Object.assign({}, record.old);
    if (store.find(id) === undefined) {
      if (!store.insert(snapshot)) {
        return null;
      }
    } else {
      store.replace(id, snapshot);
    }
    return id;
  }
}

module.exports = { DEPTH, Journal };
