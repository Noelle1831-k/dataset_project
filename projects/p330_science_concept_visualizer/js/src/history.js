"use strict";

const parser = require("./parser");

const HISTORY_CAP = 48;
const UNDO_LIMIT = 64;

class History {
  constructor() {
    this.stack = [];
  }

  record(store) {
    if (this.stack.length >= HISTORY_CAP) {
      this.stack.shift();
    }
    this.stack.push(store.snapshot());
  }

  depth() {
    return this.stack.length;
  }

  undo(store, steps) {
    let applied = 0;
    while (applied < steps && this.stack.length > 0) {
      const snap = this.stack.pop();
      store.restore(snap);
      applied += 1;
    }
    return applied;
  }
}

function undoCommand(store, hist, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const steps = parser.parseInteger(args[0]);
  if (steps === null) {
    return "ERR BAD_NUM";
  }
  if (steps < 1 || steps > UNDO_LIMIT) {
    return "ERR BAD_RANGE";
  }
  const applied = hist.undo(store, steps);
  if (applied === 0) {
    return "ERR NO_HISTORY";
  }
  return "OK UNDO " + applied;
}

module.exports = { History, undoCommand, HISTORY_CAP, UNDO_LIMIT };
