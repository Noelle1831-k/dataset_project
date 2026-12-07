"use strict";

const store = require("./store");

function pushSnapshot(state) {
  state.history.push(store.snapshotCore(state));
}

function historyDepth(state) {
  return state.history.length;
}

function canUndo(state, count) {
  return count >= 1 && count <= state.history.length;
}

function undo(state, count) {
  const depth = state.history.length;
  if (count < 1 || count > depth) {
    return false;
  }
  const target = state.history[depth - count];
  const keep = depth - count;
  while (state.history.length > keep) {
    state.history.pop();
  }
  store.restoreCore(state, target);
  state.stats.undos += 1;
  return true;
}

module.exports = { pushSnapshot, historyDepth, canUndo, undo };
