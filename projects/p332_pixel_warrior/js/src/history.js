"use strict";

// Bounded undo log of detached whole-state snapshots.

const HISTORY_LIMIT = 1024;

class UndoLog {
  constructor() {
    this.frames = [];
    this.limit = HISTORY_LIMIT;
  }

  dropOldest() {
    if (this.frames.length > 0) {
      this.frames.shift();
    }
  }

  push(snapshot, verb) {
    this.frames.push({ snapshot, verb });
    while (this.frames.length > this.limit) {
      this.dropOldest();
    }
  }

  pop() {
    if (this.isEmpty()) {
      return null;
    }
    return this.frames.pop();
  }

  isEmpty() {
    return this.frames.length === 0;
  }

  depth() {
    return this.frames.length;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { HISTORY_LIMIT, UndoLog };
