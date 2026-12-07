"use strict";

const store = require("./store");

const MAX_HISTORY = 512;

class History {
  constructor() {
    this.items = [];
  }

  clear() {
    this.items = [];
  }

  record(snapshot, action) {
    if (this.items.length >= MAX_HISTORY) {
      this.items.shift();
    }
    this.items.push({ snapshot, action });
  }

  undo() {
    if (this.items.length === 0) {
      return undefined;
    }
    return this.items.pop();
  }

  replay(state) {
    const item = this.undo();
    if (item === undefined) {
      return undefined;
    }
    const restored = store.cloneState(item.snapshot);
    Object.assign(state, restored);
    return item.action;
  }
}

function journalSize(history) {
  return history.items.length;
}

module.exports = { History, journalSize };
