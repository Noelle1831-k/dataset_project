"use strict";

const MAX_HISTORY = 64;

class History {
  constructor(limit) {
    this.limit = limit || MAX_HISTORY;
    this.frames = [];
  }

  size() {
    return this.frames.length;
  }

  record(snapshot) {
    this.frames.push(snapshot);
    if (this.frames.length > this.limit) {
      this.frames.shift();
    }
  }

  undo() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames.pop();
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { MAX_HISTORY, History };
