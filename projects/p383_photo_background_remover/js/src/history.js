"use strict";

const { Err } = require("./parser");

class Entry {
  constructor(op, imageId, snapshot) {
    this.op = op;
    this.imageId = imageId;
    this.snapshot = snapshot;
  }
}

class History {
  constructor(limit) {
    this.limit = limit === undefined ? 200 : limit;
    this.entries = [];
  }

  push(op, imageId, snapshot) {
    this.entries.push(new Entry(op, imageId, snapshot));
    if (this.entries.length > this.limit) {
      this.entries = this.entries.slice(this.entries.length - this.limit);
    }
  }

  depth() {
    return this.entries.length;
  }

  undo(store) {
    if (this.entries.length === 0) {
      throw new Err("EMPTY_UNDO");
    }
    const entry = this.entries.pop();
    if (entry.snapshot === null) {
      store.discard(entry.imageId);
    } else {
      store.restore(entry.snapshot);
    }
    return entry.op;
  }
}

module.exports = { Entry, History };
