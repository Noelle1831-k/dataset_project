"use strict";

// Bounded undo stack: records inverse snapshots and replays them.

const { cloneItem } = require("./store");

function push(store, action, snapshot, itemId) {
  let id = itemId;
  if (id === undefined) {
    id = null;
  }
  if (snapshot !== null && snapshot !== undefined) {
    id = snapshot.id;
  }
  const extra = { alerts: store.alerts, threshold: store.threshold, id };
  return store.push(action, snapshot, extra);
}

function depth(store) {
  return store.history.length;
}

function undo(tokens, store) {
  if (tokens.length !== 0) {
    return "ERR SYNTAX";
  }
  return applyUndo(store);
}

function applyUndo(store) {
  const entry = store.pop();
  if (entry === null) {
    return "ERR EMPTY";
  }
  const extra = entry.extra;
  store.alerts = extra.alerts;
  store.threshold = extra.threshold;
  const action = entry.action;
  const snapshot = entry.item;
  if (action === "ADD") {
    if (extra.id !== null) {
      store.remove(extra.id);
    }
  } else if (action === "DEL") {
    if (snapshot !== null) {
      store.put(cloneItem(snapshot));
    }
  } else if (action === "SET") {
    // Threshold is already restored above.
  } else if (snapshot !== null) {
    store.put(cloneItem(snapshot));
  }
  return "OK UNDO " + action;
}

module.exports = { push, depth, undo, applyUndo };
