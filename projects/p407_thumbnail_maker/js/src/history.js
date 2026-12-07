"use strict";

const store = require("./store");

const MAX_HISTORY = 1000;
const historyStack = [];

function recordState(state) {
  if (historyStack.length >= MAX_HISTORY) {
    historyStack.shift();
  }
  historyStack.push(store.cloneState(state));
}

function depth() {
  return historyStack.length;
}

function clearHistory() {
  historyStack.length = 0;
}

function undoCommand(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const parser = require("./parser");
  const count = parser.parseUint(tokens[1], 1, MAX_HISTORY);
  if (count === null) {
    return "ERR RANGE";
  }
  if (historyStack.length === 0) {
    return "ERR UNDO_EMPTY";
  }
  let done = 0;
  while (done < count && historyStack.length > 0) {
    const snapshot = historyStack.pop();
    store.restoreState(state, snapshot);
    done += 1;
  }
  return `UNDONE ${done} ${historyStack.length}`;
}

module.exports = {
  MAX_HISTORY, recordState, depth, clearHistory, undoCommand,
};
