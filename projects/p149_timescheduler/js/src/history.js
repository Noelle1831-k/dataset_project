"use strict";

const store = require("./store");

function record(state, command) {
  const snapshot = store.cloneState(state);
  state.history.push({ command: command, snapshot: snapshot });
  if (state.history.length > store.HISTORY_LIMIT) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  store.restoreState(state, entry.snapshot);
  return entry.command;
}

function depth(state) {
  return state.history.length;
}

function peekCommand(state) {
  if (state.history.length === 0) {
    return null;
  }
  return state.history[state.history.length - 1].command;
}

module.exports = {
  record: record,
  undo: undo,
  depth: depth,
  peekCommand: peekCommand,
};
