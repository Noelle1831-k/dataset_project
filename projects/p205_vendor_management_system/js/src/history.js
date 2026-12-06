"use strict";

const MAX_DEPTH = 64;

class History {
  constructor() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }

  record(store) {
    this.stack.push(store.cloneItems());
    if (this.stack.length > MAX_DEPTH) {
      this.stack.shift();
    }
  }

  undo(store) {
    if (this.stack.length === 0) {
      return false;
    }
    const items = this.stack.pop();
    store.loadItems(items);
    return true;
  }

  peekCount() {
    if (this.stack.length === 0) {
      return 0;
    }
    return this.stack[this.stack.length - 1].length;
  }
}

module.exports = { History, MAX_DEPTH };
