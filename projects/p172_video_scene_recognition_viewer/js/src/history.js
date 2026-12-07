"use strict";

const { parseInteger } = require("./parser");
const { MAX_HISTORY } = require("./store");

function remember(store) {
  const snap = store.snapshot();
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(snap);
  return snap;
}

function clear(store) {
  store.history = [];
}

function handleUndo(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const steps = parseInteger(args[0], 1, MAX_HISTORY);
  if (steps === null) {
    return ["ERR ARG"];
  }
  if (store.history.length === 0) {
    return ["ERR UNDO"];
  }
  let applied = 0;
  while (applied < steps && store.history.length > 0) {
    const snap = store.history.pop();
    store.restore(snap);
    applied += 1;
  }
  return ["OK UNDO " + String(applied)];
}

module.exports = { remember, clear, handleUndo };
