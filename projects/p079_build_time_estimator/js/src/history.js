"use strict";

const storeModule = require("./store");

function initHistory() {
  return { actions: [] };
}

function record(hist, kind, id, field = null, oldValue = null, snapshot = null) {
  hist.actions.push({ kind, id, field, oldValue, snapshot });
}

function cmdUndo(store, hist) {
  if (hist.actions.length === 0) {
    return "ERR NO_UNDO";
  }
  const action = hist.actions.pop();
  if (action.kind === "ADD") {
    const removed = storeModule.removeItem(store, action.id);
    if (removed === null) {
      return "ERR NOT_FOUND";
    }
    return "OK UNDO ADD " + action.id;
  }
  if (action.kind === "SET") {
    const item = storeModule.findItem(store, action.id);
    if (item === undefined || action.field === null) {
      return "ERR NOT_FOUND";
    }
    storeModule.setField(item, action.field, action.oldValue);
    return "OK UNDO SET " + action.id;
  }
  if (action.kind === "DEL") {
    const restored = storeModule.restoreItem(store, action.snapshot);
    if (restored === null) {
      return "ERR EXISTS";
    }
    return "OK UNDO DEL " + action.id;
  }
  return "ERR NO_UNDO";
}

module.exports = { initHistory, record, cmdUndo };
