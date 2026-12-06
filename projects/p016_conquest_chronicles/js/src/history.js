"use strict";

const { MAX_HISTORY } = require("./store");

function record(store) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(store.snapshot());
}

function undo(store, steps) {
  if (steps <= 0) {
    return -1;
  }
  const available = store.history.length;
  if (available === 0) {
    return 0;
  }
  const bounded = Math.min(steps, MAX_HISTORY);
  const actual = Math.min(bounded, available);
  const snapshot = store.history[available - actual];
  store.restore(snapshot);
  store.history.splice(available - actual, actual);
  return actual;
}

function size(store) {
  return store.history.length;
}

module.exports = { record, undo, size };
