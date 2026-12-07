"use strict";

const store = require("./store");

const MAX_HISTORY = 16;

function record(state, label) {
  const entry = { label: label, state: store.snapshot(state) };
  state.history.push(entry);
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    return "ERR NO_UNDO";
  }
  const entry = state.history.pop();
  store.restore(state, entry.state);
  return "OK UNDO " + state.history.length;
}

function depth(state) {
  return state.history.length;
}

function last_label(state) {
  if (state.history.length === 0) {
    return "-";
  }
  return state.history[state.history.length - 1].label;
}

module.exports = { MAX_HISTORY, record, undo, depth, last_label };
