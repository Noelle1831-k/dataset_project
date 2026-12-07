"use strict";

const { parseInteger, parseCount, inRange } = require("./parser");
const { ERR_ARGS, ERR_NUM, ERR_RANGE, ERR_EMPTY } = require("./mutations");

const HISTORY_LIMIT = 32;

class History {
  constructor(limit = HISTORY_LIMIT) {
    this.limit = limit;
    this.stack = [];
  }

  size() {
    return this.stack.length;
  }

  push(store) {
    this.stack.push(store.snapshot());
    while (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  drop() {
    if (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  rollback(store, steps) {
    let used = 0;
    while (used < steps && this.stack.length > 0) {
      const snap = this.stack.pop();
      store.restore(snap);
      used += 1;
    }
    return used;
  }
}

function doUndo(store, history, tokens) {
  if (!parseCount(tokens, 1, 2)) {
    return [[ERR_ARGS], false];
  }
  let steps = 1;
  if (tokens.length === 2) {
    const [value, ok] = parseInteger(tokens[1]);
    if (!ok) {
      return [[ERR_NUM], false];
    }
    steps = value;
  }
  if (!inRange(steps, 1, 32)) {
    return [[ERR_RANGE], false];
  }
  if (history.size() === 0) {
    return [[ERR_EMPTY], false];
  }
  const used = history.rollback(store, steps);
  return [[`OK UNDO ${used}`], true];
}

module.exports = { HISTORY_LIMIT, History, doUndo };
