"use strict";

const store = require("./store");
const MAX_HISTORY = 64;

function count(stack) {
  return stack.length;
}

function available(stack) {
  return stack.length > 0;
}

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

function push(state, stack) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(cloneState(state));
}

function undo(state, stack) {
  if (!state.ready) {
    return "NOINIT";
  }
  if (!available(stack)) {
    return "UNDO";
  }
  const saved = stack.pop();
  store.replaceState(state, saved);
  return null;
}

function reset(stack) {
  stack.length = 0;
}

module.exports = { count, available, cloneState, push, undo, reset };
