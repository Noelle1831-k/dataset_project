"use strict";

const { CliError } = require("./parser");
const store = require("./store");

function isEmpty(state) {
  return state.history.length === 0;
}

function trim(state) {
  let removed = 0;
  while (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
    removed += 1;
  }
  return removed;
}

function record(state) {
  const snap = store.snapshotMap(state);
  state.history.push(snap);
  trim(state);
  return state.history.length;
}

function undo(state) {
  store.ensureReady(state);
  if (isEmpty(state)) {
    throw new CliError("EMPTY_HISTORY");
  }
  const snap = state.history.pop();
  store.restoreMap(state, snap);
  return snap;
}

function depth(state) {
  let total = 0;
  for (const unused of state.history) {
    total += 1;
  }
  return total;
}

module.exports = { isEmpty, trim, record, undo, depth };
