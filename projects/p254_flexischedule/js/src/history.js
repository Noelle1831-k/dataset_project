"use strict";

class History {
  constructor() {
    this.entries = [];
    this.depthLimit = 64;
  }

  push(cmd, store) {
    if (this.entries.length >= this.depthLimit) {
      this.entries.shift();
    }
    this.entries.push({ cmd: cmd, snap: store.snapshot() });
  }

  empty() {
    return this.entries.length === 0;
  }

  undo(store) {
    if (this.empty()) {
      return "ERR E_EMPTY";
    }
    const entry = this.entries.pop();
    store.restore(entry.snap);
    return "OK " + entry.cmd;
  }

  depth() {
    return this.entries.length;
  }
}

module.exports = { History };
