"use strict";

const store = require("./store");

function newHistory() {
  return { entries: [] };
}

function clear(history) {
  history.entries = [];
}

function record(history, label, saved) {
  history.entries.push({ label: label, state: store.snapshot(saved) });
  while (history.entries.length > store.HISTORY_LIMIT) {
    history.entries.shift();
  }
}

function depth(history) {
  return history.entries.length;
}

function lastLabel(history) {
  if (history.entries.length === 0) {
    return "-";
  }
  return history.entries[history.entries.length - 1].label;
}

function undo(history, state) {
  if (history.entries.length === 0) {
    return "ERR NO_HISTORY";
  }
  const entry = history.entries.pop();
  store.restore(state, entry.state);
  return "OK UNDO " + entry.label;
}

module.exports = { newHistory, clear, record, depth, lastLabel, undo };
