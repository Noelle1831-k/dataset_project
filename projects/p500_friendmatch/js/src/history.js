"use strict";
const { MAX_HISTORY } = require("./store");

class History {
  constructor(limit = MAX_HISTORY) {
    this.limit = limit;
    this.entries = [];
  }

  record(action, snapshot) {
    this.entries.push({ action, snapshot });
    while (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  undo() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  depth() {
    return this.entries.length;
  }
}

function performUndo(history, store) {
  const entry = history.undo();
  if (entry === null) {
    return "ERR NO_HISTORY";
  }
  store.restore(entry.snapshot);
  return "OK UNDO " + entry.action;
}

module.exports = { History, performUndo };
