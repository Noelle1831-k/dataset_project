"use strict";

const { MAX_HIST } = require("./parser");

class History {
  constructor() {
    this.snaps = [];
  }

  depth() {
    return this.snaps.length;
  }

  push(store) {
    if (this.snaps.length >= MAX_HIST) {
      this.snaps.shift();
    }
    this.snaps.push(store.snapshot());
    return this.snaps.length;
  }

  drop() {
    if (this.snaps.length > 0) {
      this.snaps.pop();
    }
    return this.snaps.length;
  }

  undo(store, steps) {
    if (steps < 1 || steps > this.snaps.length) {
      return -1;
    }
    const index = this.snaps.length - steps;
    const saved = this.snaps[index];
    while (this.snaps.length > index) {
      this.snaps.pop();
    }
    store.restore(saved);
    return this.snaps.length;
  }
}

function doUndo(store, history, args) {
  let steps = 1;
  if (args.length === 1) {
    if (!/^[0-9]+$/.test(args[0])) {
      return ["ERR NUM"];
    }
    steps = parseInt(args[0], 10);
    if (steps < 1 || steps > MAX_HIST) {
      return ["ERR NUM"];
    }
  } else if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const left = history.undo(store, steps);
  if (left < 0) {
    return ["ERR UNDO"];
  }
  return ["OK UNDO " + steps + " " + left];
}

module.exports = { History, doUndo };
