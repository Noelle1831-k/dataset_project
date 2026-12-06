"use strict";

const MAX_SNAPSHOTS = 64;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_SNAPSHOTS : limit;
    this.frames = [];
  }

  record(store) {
    this.frames.push(store.snapshot());
    while (this.frames.length > this.limit) {
      this.frames.shift();
    }
  }

  depth() {
    return this.frames.length;
  }

  rollback(store) {
    if (this.frames.length === 0) {
      return false;
    }
    const frozen = this.frames.pop();
    store.restore(frozen);
    return true;
  }

  clear() {
    this.frames = [];
  }

  summarize() {
    if (this.frames.length === 0) {
      return "empty";
    }
    return "frames=" + String(this.frames.length);
  }
}

module.exports = { History, MAX_SNAPSHOTS };
