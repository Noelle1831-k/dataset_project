"use strict";

class History {
  constructor() {
    this.frames = [];
    this.depthLimit = 4096;
  }

  record(entry) {
    if (entry === null || entry === undefined) {
      return false;
    }
    if (this.frames.length >= this.depthLimit) {
      this.frames.shift();
    }
    this.frames.push(entry);
    return true;
  }

  empty() {
    return this.frames.length === 0;
  }

  size() {
    return this.frames.length;
  }

  undo(store) {
    if (this.frames.length === 0) {
      return null;
    }
    const entry = this.frames.pop();
    const prev = entry.prev;
    const vid = entry.id;
    if (prev === null) {
      store.remove(vid);
    } else {
      store.put(prev.clone());
    }
    return entry;
  }

  drain() {
    while (!this.empty()) {
      this.frames.pop();
    }
    return this.frames.length;
  }
}

module.exports = { History };
