"use strict";

const storeModule = require("./store");

function prune(store) {
  let overflow = store.history.length - storeModule.MAX_HISTORY;
  while (overflow > 0) {
    store.history.shift();
    overflow -= 1;
  }
}

function push(store) {
  store.history.push(store.snapshot());
  prune(store);
}

function depth(store) {
  return store.history.length;
}

function canUndo(store) {
  return store.history.length > 0;
}

function rewind(store, target) {
  while (store.history.length > target) {
    const snap = store.history.pop();
    store.restore(snap);
  }
  return store.history.length;
}

function undo(store) {
  if (!canUndo(store)) {
    return ["ERR EMPTY"];
  }
  const remaining = rewind(store, depth(store) - 1);
  return ["OK UNDO " + remaining];
}

module.exports = { prune, push, depth, canUndo, rewind, undo };
