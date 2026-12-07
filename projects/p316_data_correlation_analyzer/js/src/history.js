"use strict";

const syntax = require("./parser.js");

class History {
  constructor() {
    this.entries = [];
  }

  record(command, store) {
    if (this.entries.length >= syntax.HISTORY_CAP) {
      this.entries.shift();
    }
    this.entries.push([command, store.snapshot()]);
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    store.restore(entry[1]);
    return entry[0];
  }

  depth() {
    return this.entries.length;
  }

  labels() {
    const names = [];
    for (let pos = this.entries.length - 1; pos >= 0; pos -= 1) {
      names.push(this.entries[pos][0]);
    }
    return names;
  }
}

module.exports = { History };
