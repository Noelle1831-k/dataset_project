"use strict";

const LIMIT = 64;

class History {
  constructor() {
    this.stack = [];
    this.depth = 0;
  }

  push(st) {
    this.pushSnapshot(st.clone());
  }

  pushSnapshot(snap) {
    this.stack.push(snap);
    this.depth = this.stack.length;
    while (this.stack.length > LIMIT) {
      this.stack.shift();
    }
  }

  undo() {
    if (this.stack.length === 0) {
      return null;
    }
    const snap = this.stack.pop();
    this.depth = this.stack.length;
    return snap;
  }

  count() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
    this.depth = 0;
  }
}

module.exports = { History };
