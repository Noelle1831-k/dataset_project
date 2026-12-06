"use strict";

const store = require("./store");

function record(state) {
  const stack = state.history;
  if (stack.length >= store.MAX_HISTORY) {
    stack.shift();
  }
  stack.push(store.snapshot(state));
}

function depth(state) {
  return state.history.length;
}

function undo(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return null;
  }
  const saved = stack.pop();
  saved.history = stack;
  const tick = saved.tick;
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, saved);
  return tick;
}

function clear(state) {
  state.history = [];
  return 0;
}

module.exports = { record, depth, undo, clear };
