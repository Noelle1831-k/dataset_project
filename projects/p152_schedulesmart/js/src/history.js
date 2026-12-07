"use strict";

const { HISTORY_LIMIT } = require("./store");

class History {
  constructor() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  record(store) {
    this.frames.push(store.snapshot());
    let overflow = this.frames.length - HISTORY_LIMIT;
    while (overflow > 0) {
      this.frames.shift();
      overflow -= 1;
    }
  }

  undo(store) {
    if (this.frames.length === 0) {
      return false;
    }
    const frame = this.frames.pop();
    store.restore(frame);
    return true;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { History };
