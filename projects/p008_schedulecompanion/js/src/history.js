"use strict";

const UNDO_LIMIT = 100;

class History {
  constructor() {
    this.entries = [];
    this.limit = UNDO_LIMIT;
  }

  push(op, snapshot) {
    this.entries.push({ op, snapshot });
    this.trim();
  }

  trim() {
    while (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  empty() {
    return this.entries.length === 0;
  }

  depth() {
    return this.entries.length;
  }
}

module.exports = { History, UNDO_LIMIT };
