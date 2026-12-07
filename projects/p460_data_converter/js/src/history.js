"use strict";

const parser = require("./parser");
const store = require("./store");

function push(state) {
  const snap = {};
  for (const name of Object.keys(state.datasets)) {
    snap[name] = store.cloneDs(state.datasets[name]);
  }
  state.history.push(snap);
  if (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
  }
}

function cmdUndo(state, args) {
  if (args.length > 1) {
    return "ERR SYNTAX";
  }
  const steps = args.length === 0 ? 1 : parser.parseK(args[0]);
  if (steps === null) {
    return "ERR BAD_ARG";
  }
  const stack = state.history;
  if (steps === 0) {
    return "OK UNDO 0 " + stack.length;
  }
  if (stack.length === 0) {
    return "ERR NO_HISTORY";
  }
  const applied = Math.min(steps, stack.length);
  for (let step = 0; step < applied; step += 1) {
    state.datasets = stack.pop();
  }
  return "OK UNDO " + applied + " " + stack.length;
}

module.exports = { push, cmdUndo };
