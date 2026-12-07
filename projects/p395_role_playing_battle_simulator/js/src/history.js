"use strict";

const { ParseError } = require("./parser");

const MAX_HISTORY = 128;

class History {
  constructor() {
    this.snapshots = [];
    this.labels = [];
  }

  record(battle, action) {
    this.snapshots.push(battle.clone());
    this.labels.push(action);
    if (this.snapshots.length > MAX_HISTORY) {
      this.snapshots.shift();
      this.labels.shift();
    }
  }

  pop() {
    if (this.snapshots.length === 0) {
      throw new ParseError("ERR_EMPTY_HISTORY");
    }
    return { snapshot: this.snapshots.pop(), label: this.labels.pop() };
  }
}

function record(history, battle, action) {
  history.record(battle, action);
}

function undo(battle, history, args) {
  if (args.length !== 0) {
    throw new ParseError("ERR_ARG_COUNT");
  }
  const saved = history.pop();
  battle.restore(saved.snapshot);
  return "OK UNDO " + saved.label;
}

module.exports = { MAX_HISTORY, History, record, undo };
