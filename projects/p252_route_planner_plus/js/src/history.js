"use strict";

const { cloneRoute } = require("./store");

class History {
  constructor(limit = 256) {
    this.limit = limit;
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  remember(label, store) {
    const saved = {};
    for (const rid of Object.keys(store.routes)) {
      saved[rid] = cloneRoute(store.get(rid));
    }
    this.entries.push([label, saved]);
    if (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const [label, saved] = this.entries.pop();
    store.restore(saved);
    return label;
  }
}

function undoCommand(history, store) {
  const label = history.undo(store);
  if (label === null) {
    return [false, "ERR UNDO_EMPTY"];
  }
  return [true, "OK UNDO " + label];
}

module.exports = { History, undoCommand };
