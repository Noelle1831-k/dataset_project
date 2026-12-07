"use strict";

const { cloneStore } = require("./store");
const { MAX_HISTORY } = require("./parser");

class History {
  constructor() {
    this.stack = [];
    this.revs = 0;
  }

  push(store) {
    this.stack.push(cloneStore(store));
    this.revs += 1;
    while (this.stack.length > MAX_HISTORY) {
      this.stack.shift();
    }
  }

  depth() {
    return this.stack.length;
  }

  undo(store, count) {
    let restored = null;
    for (let i = 0; i < count; i += 1) {
      restored = this.stack.pop();
    }
    return restored;
  }

  clear() {
    this.stack = [];
  }
}

module.exports = { History };
