"use strict";

const store = require("./store");

function pushSnapshot(state, label) {
  const stack = state.history;
  while (stack.length >= store.MAX_HISTORY) {
    stack.shift();
  }
  const snap = store.cloneState(state);
  snap.label = label;
  stack.push(snap);
  return true;
}

function dropSnapshot(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return null;
  }
  const snap = stack.pop();
  return snap.label;
}

function undoLast(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return null;
  }
  const snap = stack.pop();
  const label = snap.label;
  store.restoreState(state, snap);
  return label;
}

function depth(state) {
  let total = 0;
  for (let i = 0; i < state.history.length; i += 1) {
    total += 1;
  }
  return total;
}

module.exports = {
  pushSnapshot,
  dropSnapshot,
  undoLast,
  depth,
};
