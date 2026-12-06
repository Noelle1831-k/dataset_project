"use strict";

class History {
  constructor(limit) {
    this.frames = [];
    this.limit = limit === undefined ? 40 : limit;
  }

  record(label, store) {
    this.frames.push([label, store.snapshot()]);
    while (this.frames.length > this.limit) {
      this.frames.shift();
    }
  }

  undo(store) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    store.restore(frame[1]);
    return frame[0];
  }

  peekLabel() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames[this.frames.length - 1][0];
  }
}

module.exports = { History };
