"use strict";

const HISTORY_LIMIT = 256;

class History {
  constructor() {
    this.frames = [];
  }

  clear() {
    this.frames = [];
  }

  record(store) {
    if (this.frames.length >= HISTORY_LIMIT) {
      this.frames.shift();
    }
    this.frames.push(store.snapshot());
  }

  depth() {
    return this.frames.length;
  }

  undo(store) {
    if (this.frames.length === 0) {
      return false;
    }
    const snapshot = this.frames.pop();
    store.restore(snapshot);
    return true;
  }
}

function cmdUndo(store, history, tokens) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  if (!history.undo(store)) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + store.today;
}

module.exports = { HISTORY_LIMIT, History, cmdUndo };
