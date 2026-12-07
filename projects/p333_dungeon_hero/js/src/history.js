"use strict";

const parser = require("./parser");
const store = require("./store");

function depth(state) {
  return state.history.length;
}

function push(state) {
  if (state.hero === null) {
    return;
  }
  const snaps = state.history;
  if (snaps.length >= parser.MAX_HISTORY) {
    snaps.shift();
  }
  snaps.push(store.snapshot(state));
}

function undo(state, steps) {
  const snaps = state.history;
  if (snaps.length === 0) {
    return 0;
  }
  let actual = steps;
  if (actual > snaps.length) {
    actual = snaps.length;
  }
  let target = null;
  let remaining = actual;
  while (remaining > 0) {
    target = snaps.pop();
    remaining -= 1;
  }
  if (target !== null) {
    store.restore(state, target);
  }
  return actual;
}

module.exports = {
  depth,
  push,
  undo,
};
