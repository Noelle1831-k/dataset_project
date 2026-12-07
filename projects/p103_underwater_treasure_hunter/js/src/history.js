"use strict";

const store = require("./store");

const MAX_HISTORY = 512;

function canUndo(state) {
  return state.history.length > 0;
}

function pruneHistory(state) {
  while (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function pushHistory(state) {
  const snapshot = store.snapshotState(state);
  state.history.push(snapshot);
  pruneHistory(state);
}

function undoCommand(state) {
  if (!canUndo(state)) {
    console.log("ERR NO_HISTORY");
    return;
  }
  const snapshot = state.history.pop();
  store.restoreState(state, snapshot);
  state.undos += 1;
  console.log(`OK UNDO actions=${state.ops} oxygen=${state.oxygen}`);
}

module.exports = { canUndo, pushHistory, undoCommand };
