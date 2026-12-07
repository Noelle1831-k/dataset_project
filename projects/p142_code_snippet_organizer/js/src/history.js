"use strict";

const MAX_HISTORY = 64;

class History {
  constructor() {
    this.frames = [];
  }

  record(store, action) {
    this.frames.push({ action: action, snapshot: store.snapshot() });
    while (this.frames.length > MAX_HISTORY) {
      this.frames.shift();
    }
  }

  undo(store) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    store.restore(frame.snapshot);
    return frame.action;
  }

  depth() {
    return this.frames.length;
  }

  lastAction() {
    if (this.frames.length === 0) {
      return "-";
    }
    return this.frames[this.frames.length - 1].action;
  }
}

module.exports = { History, MAX_HISTORY };
