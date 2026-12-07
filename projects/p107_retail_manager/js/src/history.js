"use strict";

const store = require("./store");

const MAX_DEPTH = 100;

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  push(snap) {
    if (this.stack.length >= MAX_DEPTH) {
      this.stack.shift();
    }
    this.stack.push(snap);
  }

  canUndo() {
    return this.stack.length > 0;
  }

  undo(state) {
    if (this.stack.length === 0) {
      return false;
    }
    const snap = this.stack.pop();
    store.restore(state, snap);
    return true;
  }

  depth() {
    return this.stack.length;
  }
}

module.exports = { History, MAX_DEPTH };
