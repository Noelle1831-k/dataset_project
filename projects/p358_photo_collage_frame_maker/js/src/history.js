"use strict";

const store = require("./store");

function cloneState(state) {
  return state.clone();
}

class History {
  constructor(depth = store.UNDO_DEPTH) {
    this.depth = depth;
    this.stack = [];
  }

  push(state) {
    if (this.depth <= 0) {
      return;
    }
    if (this.stack.length >= this.depth) {
      this.stack.shift();
    }
    this.stack.push(cloneState(state));
  }

  last() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1];
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }

  size() {
    return this.stack.length;
  }

  isEmpty() {
    return this.stack.length === 0;
  }
}

module.exports = { History, cloneState };
