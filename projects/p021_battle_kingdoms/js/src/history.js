"use strict";

const MAX_DEPTH = 64;

class History {
  constructor() {
    this.frames = [];
    this.recorded = 0;
  }

  push(snap) {
    this.frames.push(snap);
    this.recorded += 1;
    let overflow = this.frames.length - MAX_DEPTH;
    while (overflow > 0) {
      this.frames.shift();
      overflow -= 1;
    }
  }

  undo(store, steps) {
    if (steps < 1) {
      return "ERR ARG";
    }
    if (this.frames.length === 0) {
      return "ERR EMPTY";
    }
    let applied = 0;
    while (applied < steps && this.frames.length > 0) {
      const snap = this.frames.pop();
      store.restore(snap);
      applied += 1;
    }
    const remaining = this.frames.length;
    return "OK UNDO " + applied + " " + remaining;
  }

  depth() {
    return this.frames.length;
  }

  total() {
    return this.recorded;
  }
}

module.exports = { History };
