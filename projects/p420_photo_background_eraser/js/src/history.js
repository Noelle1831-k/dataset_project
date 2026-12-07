"use strict";

const store = require("./store");

class History {
  constructor(limit) {
    this.limit = limit;
    this.entries = [];
  }

  push(snap) {
    this.entries.push(snap);
    while (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  undo() {
    if (this.entries.length === 0) {
      return [false, null];
    }
    return [true, this.entries.pop()];
  }
}

function capture(engine) {
  return store.snapshot(engine.canvas);
}

function commit(history, snap) {
  history.push(snap);
}

function rollback(history, engine) {
  const popped = history.undo();
  if (!popped[0]) {
    return false;
  }
  engine.canvas = store.restore(popped[1]);
  return true;
}

module.exports = { History, capture, commit, rollback };
