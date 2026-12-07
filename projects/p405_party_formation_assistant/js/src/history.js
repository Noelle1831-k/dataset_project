"use strict";

const CAPACITY = 64;

class History {
  constructor() {
    this.frames = [];
  }

  reset() {
    this.frames = [];
  }

  trim() {
    let overflow = this.frames.length - CAPACITY;
    while (overflow > 0) {
      this.frames.shift();
      overflow -= 1;
    }
  }

  push(store) {
    this.trim();
    this.frames.push(store.snapshot());
  }

  depth() {
    return this.frames.length;
  }

  undo(store) {
    if (this.frames.length === 0) {
      return false;
    }
    const snap = this.frames.pop();
    store.restore(snap);
    return true;
  }
}

module.exports = { History };
