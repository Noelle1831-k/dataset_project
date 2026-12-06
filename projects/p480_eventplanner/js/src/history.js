"use strict";

const store_mod = require("./store");

const MAX_HISTORY = 128;

class History {
  constructor(limit) {
    this.stack = [];
    this.limit = limit === undefined ? MAX_HISTORY : limit;
  }

  push(store) {
    if (this.stack.length >= this.limit) {
      this.stack = this.stack.slice(1);
    }
    this.stack.push(store_mod.snapshot(store));
  }

  undo(store) {
    if (this.stack.length === 0) {
      return false;
    }
    const snap = this.stack.pop();
    store_mod.restore(store, snap);
    return true;
  }

  depth() {
    return this.stack.length;
  }
}

function cmd_undo(store, hist) {
  if (!hist.undo(store)) {
    return ["ERR UNDO_EMPTY"];
  }
  return ["OK UNDO"];
}

module.exports = { MAX_HISTORY, History, cmd_undo };
