"use strict";
// Undo journal: pre-mutation snapshots replayed in LIFO order.

const store = require("./store");

function record(state, action, pid, snapshot) {
  state.history.push({ action: action, id: pid, snapshot: snapshot });
}

function depth(state) {
  return state.history.length;
}

function peek(state) {
  if (state.history.length === 0) {
    return null;
  }
  return state.history[state.history.length - 1];
}

function undo(state) {
  const entry = peek(state);
  if (entry === null) {
    return null;
  }
  state.history.pop();
  if (entry.snapshot === null) {
    store.dropProduct(state, entry.id);
  } else {
    store.putProduct(state, entry.id, store.cloneProduct(entry.snapshot));
  }
  return entry;
}

module.exports = { record, depth, peek, undo };
