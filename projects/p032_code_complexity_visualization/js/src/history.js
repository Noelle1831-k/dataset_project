"use strict";

const store = require("./store");
const MAX_HISTORY = 4096;

function record(state, action, snap) {
  const stack = state.undo;
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push({ action, snap });
  return stack.length;
}

function canUndo(state) {
  return state.undo.length > 0;
}

function pending(state) {
  if (!canUndo(state)) {
    return null;
  }
  return state.undo[state.undo.length - 1].action;
}

function undo(state) {
  if (!canUndo(state)) {
    return "ERR UNDO";
  }
  const entry = state.undo.pop();
  store.restore(state, entry.snap);
  return "OK UNDO " + entry.action;
}

module.exports = { record, canUndo, pending, undo };
