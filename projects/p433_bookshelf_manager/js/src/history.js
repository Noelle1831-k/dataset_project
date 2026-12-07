"use strict";

const S = require("./store");

class History {
  constructor() {
    this.states = [];
    this.limit = S.MAX_HISTORY;
  }

  record(current) {
    this.states.push(current.clone());
    if (this.states.length > this.limit) {
      this.states.shift();
    }
  }

  undo(current) {
    if (this.states.length === 0) {
      return false;
    }
    const saved = this.states.pop();
    current.restore(saved);
    return true;
  }

  depth() {
    return this.states.length;
  }

  clear() {
    this.states = [];
  }
}

module.exports = { History };
