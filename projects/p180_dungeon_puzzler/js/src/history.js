"use strict";

const parser = require("./parser");
const history = require("./history");

const HISTORY_LIMIT = 256;

class History {
  constructor() {
    this.stack = [];
    this.journal = [];
  }

  clear() {
    this.stack = [];
    this.journal = [];
  }

  size() {
    return this.stack.length;
  }

  push(label, snap) {
    this.stack.push(snap);
    this.journal.push(label);
    while (this.stack.length > HISTORY_LIMIT) {
      this.stack.shift();
      this.journal.shift();
    }
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    const snap = this.stack.pop();
    if (this.journal.length > 0) {
      this.journal.pop();
    }
    return snap;
  }

  labels() {
    return this.journal.slice();
  }
}

function undo(store, hist) {
  const snap = hist.pop();
  if (snap === null) {
    return ["ERR UNDO"];
  }
  store.restore(snap);
  return ["OK UNDO " + String(hist.size())];
}

module.exports = { HISTORY_LIMIT, History, undo };
