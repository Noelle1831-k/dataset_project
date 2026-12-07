"use strict";

const LIMIT = 64;

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  push(snap) {
    this.stack.push(snap);
    while (this.stack.length > LIMIT) {
      this.stack.shift();
    }
  }

  size() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return false;
    }
    const snap = this.stack.pop();
    store.restore(snap);
    return true;
  }

  peekTick() {
    if (this.stack.length === 0) {
      return -1;
    }
    return this.stack[this.stack.length - 1].tick;
  }
}

module.exports = { History, LIMIT };
