"use strict";

const store = require("./store");

const MAX_HISTORY = 64;

class History {
  constructor() {
    this.snapshots = [];
  }

  record(catalog) {
    this.snapshots.push(store.cloneCatalog(catalog));
    while (this.snapshots.length > MAX_HISTORY) {
      this.snapshots.shift();
    }
  }

  latest() {
    if (this.snapshots.length === 0) {
      return null;
    }
    return this.snapshots[this.snapshots.length - 1];
  }

  undo() {
    const snapshot = this.latest();
    if (snapshot === null) {
      return null;
    }
    this.snapshots.pop();
    return snapshot;
  }

  depth() {
    return this.snapshots.length;
  }

  clear() {
    this.snapshots = [];
  }
}

module.exports = { MAX_HISTORY, History };
