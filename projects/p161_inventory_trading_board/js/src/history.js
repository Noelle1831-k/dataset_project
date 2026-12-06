"use strict";

const { bounded } = require("./parser");

class History {
  constructor() {
    this.snapshots = [];
  }

  clear() {
    this.snapshots = [];
  }

  record(board) {
    this.snapshots.push(board.snapshot());
  }

  depth() {
    return this.snapshots.length;
  }

  undo(board, args) {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    const count = bounded(args[0], 0, 1000000);
    if (count === null) {
      return "ERR ARG";
    }
    if (count > this.depth()) {
      return "ERR RANGE";
    }
    let steps = 0;
    while (steps < count) {
      const snap = this.snapshots.pop();
      board.restore(snap);
      steps += 1;
    }
    return `OK UNDO ${count}`;
  }
}

module.exports = { History };
