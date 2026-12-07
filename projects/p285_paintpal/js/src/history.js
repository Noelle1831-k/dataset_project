"use strict";

const storeMod = require("./store");

const MAX_HISTORY = 1000;

function record(store, kind, ident, previous) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  const snapshot = previous === null ? null : storeMod.copyItem(previous);
  store.history.push({ kind, id: ident, previous: snapshot });
}

function undo(store) {
  if (store.history.length === 0) {
    return ["ERR EMPTY"];
  }
  const action = store.history.pop();
  if (action.kind === "ADD") {
    storeMod.removeItem(store, action.id);
  } else if (action.kind === "UPDATE") {
    if (action.previous !== null) {
      storeMod.replaceItem(store, action.previous);
    }
  } else if (action.previous !== null) {
    storeMod.insertItem(store, action.previous);
  }
  return ["OK UNDO " + action.kind + " " + action.id];
}

module.exports = { MAX_HISTORY, record, undo };
