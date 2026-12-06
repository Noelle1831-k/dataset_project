"use strict";

const store = require("./store");
const MAX_HISTORY = 64;

function record(history, state, action) {
  if (history.length >= MAX_HISTORY) {
    history.shift();
  }
  history.push({ action: action, snapshot: store.cloneState(state) });
}

function undo(history) {
  if (history.length === 0) {
    return null;
  }
  return history.pop();
}

function historySize(history) {
  return history.length;
}

function lastAction(history) {
  if (history.length === 0) {
    return "NONE";
  }
  return history[history.length - 1].action;
}

function clear(history) {
  history.length = 0;
}

module.exports = { MAX_HISTORY, record, undo, historySize, lastAction, clear };
