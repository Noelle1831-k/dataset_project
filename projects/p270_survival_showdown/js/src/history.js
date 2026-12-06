"use strict";

const { CmdError } = require("./parser");
const { cloneState } = require("./store");

const DEPTH = 64;

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  record(state) {
    this.stack.push(cloneState(state));
    while (this.stack.length > DEPTH) {
      this.stack.shift();
    }
  }

  dropLast() {
    if (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  depth() {
    return this.stack.length;
  }

  undo() {
    if (this.stack.length === 0) {
      throw new CmdError("NO_UNDO");
    }
    return this.stack.pop();
  }
}

function undoLine(state) {
  return "UNDO ok tick=" + state.tick + " enemies=" + state.count() + " hp=" + state.hp;
}

module.exports = { DEPTH, History, undoLine };
