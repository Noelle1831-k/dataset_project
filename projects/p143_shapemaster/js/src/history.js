"use strict";

const store = require("./store");

const HISTORY_CAPACITY = 32;

function depth(state) {
  return state.history.length;
}

function push(state) {
  const stack = state.history;
  const frame = store.snapshot(state);
  if (stack.length >= HISTORY_CAPACITY) {
    stack.shift();
  }
  stack.push(frame);
  return stack.length;
}

function undo(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return -1;
  }
  const frame = stack.pop();
  store.restore(state, frame);
  return stack.length;
}

function clear(state) {
  const frames = state.history;
  let popped = 0;
  while (frames.length > 0) {
    frames.shift();
    popped += 1;
  }
  return popped;
}

module.exports = { HISTORY_CAPACITY, depth, push, undo, clear };
