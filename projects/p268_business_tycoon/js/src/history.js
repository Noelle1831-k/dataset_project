"use strict";

// Bounded undo stack holding full company snapshots.

const { Err } = require("./parser");

const MAX_HISTORY = 128;

class History {
  constructor() {
    this.snaps = [];
  }

  clear() {
    this.snaps = [];
  }

  push(state) {
    if (this.snaps.length >= MAX_HISTORY) {
      this.snaps.shift();
    }
    this.snaps.push(state.clone());
  }

  pop() {
    if (this.snaps.length === 0) {
      return null;
    }
    return this.snaps.pop();
  }

  depth() {
    return this.snaps.length;
  }
}

function undo(state, history, toks) {
  if (toks.length !== 1) {
    throw new Err("SYNTAX");
  }
  const snap = history.pop();
  if (snap === null) {
    throw new Err("UNDO_EMPTY");
  }
  state.restore(snap);
  return ["OK UNDO " + history.depth()];
}

module.exports = { History, MAX_HISTORY, undo };
