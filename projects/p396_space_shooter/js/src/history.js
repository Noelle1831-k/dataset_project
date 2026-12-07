"use strict";

const { restore, snapshot } = require("./store");

const MAX_HISTORY = 64;

class History {
  constructor() {
    this.snaps = [];
  }

  clear() {
    this.snaps = [];
  }

  depth() {
    return this.snaps.length;
  }

  record(game) {
    this.snaps.push(snapshot(game));
    if (this.snaps.length > MAX_HISTORY) {
      this.snaps.shift();
    }
  }

  undo(game) {
    if (this.snaps.length === 0) {
      return false;
    }
    const snap = this.snaps.pop();
    restore(game, snap);
    return true;
  }
}

function handleUndo(game, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  if (!history.undo(game)) {
    return ["ERR NOUNDO"];
  }
  return ["OK UNDO " + history.depth()];
}

module.exports = { MAX_HISTORY, History, handleUndo };
