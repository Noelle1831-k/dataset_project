"use strict";

const HISTORY_LIMIT = 32;

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  push(sq) {
    if (this.stack.length >= HISTORY_LIMIT) {
      this.stack.shift();
    }
    this.stack.push(sq.snapshot());
  }

  depth() {
    return this.stack.length;
  }

  undo(sq) {
    if (this.stack.length === 0) {
      return null;
    }
    const snap = this.stack.pop();
    sq.restore(snap);
    return snap;
  }
}

function cmdUndo(sq, hist) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  const snap = hist.undo(sq);
  if (snap === null) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + snap.planes.length + " " + snap.credits;
}

module.exports = { History, cmdUndo };
