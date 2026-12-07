"use strict";

const HISTORY_LIMIT = 64;

class History {
  constructor(limit = HISTORY_LIMIT) {
    this.limit = limit;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  record(state) {
    if (this.frames.length >= this.limit) {
      this.frames.shift();
    }
    this.frames.push(state);
  }

  undo(store) {
    if (this.frames.length === 0) {
      return false;
    }
    const rows = this.frames.pop();
    store.restore(rows);
    return true;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { History, HISTORY_LIMIT };
