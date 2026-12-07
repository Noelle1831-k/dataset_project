"use strict";

const MAX_HISTORY = require("./store").MAX_HISTORY;
const copyState = require("./store").copyState;
const restoreState = require("./store").restoreState;

function pushHistory(state, label) {
  const stack = state.history;
  stack.push({ label, snap: copyState(state) });
  while (stack.length > MAX_HISTORY) {
    stack.shift();
  }
}

function depth(state) {
  return state.history.length;
}

function lastLabel(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return "NONE";
  }
  return stack[stack.length - 1].label;
}

function cmdUndo(state, args) {
  if (args.length !== 0) {
    return "ERR ARG_COUNT";
  }
  const stack = state.history;
  if (stack.length === 0) {
    return "ERR NO_HISTORY";
  }
  const entry = stack.pop();
  restoreState(state, entry.snap);
  return "OK UNDO cmd=" + entry.label;
}

module.exports = { pushHistory, depth, lastLabel, cmdUndo };
