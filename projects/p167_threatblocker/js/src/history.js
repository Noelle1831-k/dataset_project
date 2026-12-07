"use strict";

function canUndo(store) {
  return store.history.length > 0;
}

function undo(store) {
  if (!canUndo(store)) {
    return "ERR NO_UNDO";
  }
  const restored = store.restore();
  return "OK UNDO " + restored;
}

function depth(store) {
  return store.history.length;
}

function peekSize(store) {
  if (!canUndo(store)) {
    return 0;
  }
  return store.history[store.history.length - 1].size;
}

function replayLabel(store) {
  if (!canUndo(store)) {
    return "EMPTY";
  }
  return "DEPTH" + depth(store);
}

function replayAll(store) {
  let actions = 0;
  while (canUndo(store)) {
    store.restore();
    actions += 1;
  }
  return actions;
}

module.exports = { canUndo, undo, depth, peekSize, replayLabel, replayAll };
