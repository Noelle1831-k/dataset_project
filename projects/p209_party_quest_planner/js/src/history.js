"use strict";

const store = require("./store");

class History {
  constructor() {
    this.stack = [];
  }

  push(state) {
    if (this.stack.length >= store.MAX_HISTORY) {
      this.stack.shift();
    }
    this.stack.push(state.snapshot());
  }

  undo(state) {
    if (this.stack.length === 0) {
      return false;
    }
    const snap = this.stack.pop();
    state.restore(snap);
    return true;
  }

  depth() {
    return this.stack.length;
  }
}

function cmdUndo(state, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!hist.undo(state)) {
    return ["ERR EMPTY_HISTORY"];
  }
  return [`OK UNDO TICK ${state.tick}`];
}

module.exports = {
  History,
  cmdUndo
};
