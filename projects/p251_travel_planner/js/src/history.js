"use strict";

const { HISTORY_LIMIT } = require("./store");

function record(store, op, before, after) {
  store.history.push({ op, before, after });
  while (store.history.length > HISTORY_LIMIT) {
    store.history.shift();
  }
}

function depth(store) {
  return store.history.length;
}

function cmdUndo(store, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  if (store.history.length === 0) {
    return ["ERR NO_UNDO"];
  }
  const entry = store.history.pop();
  const live = entry.after !== null ? entry.after : entry.before;
  const legId = live.id;
  if (entry.op === "ADD") {
    store.drop(legId);
  } else {
    store.put(Object.assign({}, entry.before));
  }
  return ["OK UNDO " + entry.op + " " + legId];
}

module.exports = { record, depth, cmdUndo };
