"use strict";

const { parseInRange } = require("./parser");
const { MAX_HISTORY } = require("./store");

function historyDepth(store) {
  return store.history.length;
}

function recordTransition(store, lid, layer) {
  return store.record(layer === null ? "absent" : "layer", lid, layer);
}

function undo(store, steps) {
  let applied = 0;
  const limit = steps < MAX_HISTORY ? steps : MAX_HISTORY;
  while (applied < limit && store.history.length > 0) {
    const entry = store.history.pop();
    store.restore(entry.lid, entry.layer);
    applied += 1;
  }
  return "UNDO " + applied + " " + store.history.length;
}

function handleUndo(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const steps = parseInRange(args[0], 1, 1000);
  if (steps.code !== null) {
    return "ERR " + steps.code;
  }
  return undo(store, steps.value);
}

function prune(store) {
  while (store.history.length > MAX_HISTORY) {
    store.history.shift();
  }
  return store.history.length;
}

module.exports = {
  historyDepth,
  recordTransition,
  undo,
  handleUndo,
  prune,
};
