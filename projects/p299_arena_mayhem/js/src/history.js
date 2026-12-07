"use strict";

const parser = require("./parser");

const HISTORY_LIMIT = 64;
const MAX_UNDO = 16;

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  push(arena) {
    if (this.stack.length >= HISTORY_LIMIT) {
      this.stack.shift();
    }
    this.stack.push(arena.snapshot());
  }

  depth() {
    return this.stack.length;
  }

  undo(arena, n) {
    if (n < 1 || n > MAX_UNDO || this.stack.length < n) {
      return false;
    }
    let step = 0;
    while (step < n) {
      const snapshot = this.stack.pop();
      arena.restore(snapshot);
      step += 1;
    }
    return true;
  }
}

function doUndo(arena, history, args) {
  if (args.length > 1) {
    throw new parser.CmdError("SYNTAX");
  }
  let count = 1;
  if (args.length === 1) {
    count = parser.parseBounded(args[0], 1, MAX_UNDO);
  }
  if (!history.undo(arena, count)) {
    throw new parser.CmdError("NO_UNDO");
  }
  return ["OK UNDO " + count + " " + arena.tick];
}

module.exports = { History, doUndo, HISTORY_LIMIT, MAX_UNDO };
