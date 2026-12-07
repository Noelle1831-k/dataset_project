"use strict";

const store = require("./store");

const MAX_HISTORY = 100;

function push(state, snap) {
  const stack = state.hist;
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(snap);
  return stack.length;
}

function depth(state) {
  return state.hist.length;
}

function peek(state) {
  const stack = state.hist;
  if (stack.length === 0) {
    return null;
  }
  return stack[stack.length - 1];
}

function undo(state) {
  const stack = state.hist;
  if (stack.length === 0) {
    return "NO_UNDO";
  }
  const snap = stack.pop();
  store.restore(state, snap);
  return null;
}

function clear(state) {
  state.hist = [];
  return true;
}

function replayDepth(state, steps) {
  let total = 0;
  let left = steps;
  while (left > 0 && depth(state) > 0) {
    const snap = state.hist.pop();
    store.restore(state, snap);
    total += 1;
    left -= 1;
  }
  return total;
}

module.exports = {
  MAX_HISTORY,
  push,
  depth,
  peek,
  undo,
  clear,
  replayDepth,
};
