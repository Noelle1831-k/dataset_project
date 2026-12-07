"use strict";

class History {
  constructor(limit = 64) {
    this.limit = limit;
    this.frames = [];
  }

  record(store, action) {
    const data = store.cloneData();
    this.frames.push({ action, data });
    if (this.frames.length > this.limit) {
      this.frames.shift();
    }
  }

  size() {
    return this.frames.length;
  }

  undo(store) {
    if (this.frames.length === 0) {
      return null;
    }
    const frame = this.frames.pop();
    store.restoreData(frame.data);
    return frame.action;
  }

  clear() {
    this.frames = [];
  }
}

module.exports = { History };
