"use strict";

const pr = require("./parser");

class History {
  constructor(limit) {
    this.limit = limit === undefined ? pr.HIST_MAX : limit;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  record(snap) {
    this.frames.push(snap);
    while (this.frames.length > this.limit) {
      this.frames.shift();
    }
    return this.depth();
  }

  undo(count, store) {
    if (this.frames.length < count) {
      throw new pr.CmdError("EMPTY");
    }
    let target = null;
    for (let i = 0; i < count; i++) {
      target = this.frames.pop();
    }
    store.restore(target);
    return store.count();
  }
}

module.exports = { History };
