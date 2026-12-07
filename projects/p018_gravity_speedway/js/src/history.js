"use strict";

// Undo stack facade: snapshot recording, rollback and rollback formatting.

const { arityOk } = require("./parser");

function record(state, label) {
  state.capture(label);
}

function discard(state) {
  if (state.undo.length > 0) {
    state.undo.pop();
    return true;
  }
  return false;
}

function depth(state) {
  return state.undo.length;
}

function applyUndo(state, args) {
  if (!arityOk(args, 0)) {
    return "ERR ARGS";
  }
  const label = state.restore();
  if (label === null) {
    return "ERR UNDO";
  }
  return `OK UNDO ${label}`;
}

function replayLabel(state, index) {
  if (index < 0 || index >= state.undo.length) {
    return "-";
  }
  return state.undo[index].label;
}

module.exports = {
  record,
  discard,
  depth,
  applyUndo,
  replayLabel,
};
