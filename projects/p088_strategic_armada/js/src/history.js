"use strict";

const HISTORY_LIMIT = 200;
const STACK = [];

function clear() {
  STACK.length = 0;
}

function record(state, name) {
  if (STACK.length >= HISTORY_LIMIT) {
    STACK.shift();
  }
  STACK.push([name, state.snapshot()]);
}

function depth() {
  return STACK.length;
}

function undo(state) {
  if (STACK.length === 0) {
    return null;
  }
  const entry = STACK.pop();
  const name = entry[0];
  state.restore(entry[1]);
  return name;
}

function peek_name() {
  if (STACK.length === 0) {
    return null;
  }
  return STACK[STACK.length - 1][0];
}

module.exports = { HISTORY_LIMIT, clear, record, depth, undo, peek_name };
