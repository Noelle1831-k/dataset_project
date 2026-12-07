"use strict";

const store = require("./store");

class History {
  constructor() {
    this.snapshots = [];
  }

  clear() {
    this.snapshots = [];
  }

  push(snapshot) {
    this.snapshots.push(snapshot);
    if (this.snapshots.length > store.MAX_HISTORY) {
      this.snapshots.shift();
    }
  }

  undo() {
    if (this.snapshots.length === 0) {
      return undefined;
    }
    return this.snapshots.pop();
  }

  depth() {
    return this.snapshots.length;
  }

  record(town) {
    return store.cloneTown(town);
  }

  commit(snapshot, success) {
    if (success) {
      this.push(snapshot);
    }
    return success;
  }
}

module.exports = { History };
