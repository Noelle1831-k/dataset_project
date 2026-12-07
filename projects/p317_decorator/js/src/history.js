"use strict";

class History {
  constructor(limit = 2000) {
    this.limit = limit;
    this.stack = [];
  }

  remember(store) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push(store.snapshot());
  }

  depth() {
    return this.stack.length;
  }

  undo(store, count) {
    if (count < 1 || count > this.stack.length) {
      return false;
    }
    const target = this.stack.length - count;
    const snapshot = this.stack[target];
    store.restore(snapshot);
    this.stack.splice(target);
    return true;
  }

  clear() {
    this.stack = [];
  }
}

module.exports = { History };
