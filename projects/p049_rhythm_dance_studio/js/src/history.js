"use strict";
// Whole-state rollback stack.
const MAX_HISTORY = 32;
const stack = [];

function clearHistory() {
  stack.length = 0;
}

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

function pushHistory(state, label) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push({ state: cloneState(state), label: label });
}

function undo() {
  if (stack.length === 0) {
    return null;
  }
  const entry = stack.pop();
  return { state: entry.state, message: "OK UNDO " + entry.label };
}

function historySize() {
  return stack.length;
}

module.exports = { MAX_HISTORY, clearHistory, pushHistory, undo, historySize };
