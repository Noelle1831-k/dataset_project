"use strict";

const parser = require("./parser");

function record(store, kind, event) {
  if (store.history.length >= parser.HISTORY_CAP) {
    store.history.shift();
  }
  store.history.push({ kind: kind, event: event.clone() });
}

function depth(store) {
  return store.history.length;
}

function undo(store) {
  if (store.history.length === 0) {
    return null;
  }
  const entry = store.history.pop();
  if (entry.kind === "remove") {
    store.remove(entry.event.eid);
  } else {
    store.replace(entry.event);
  }
  return entry.event;
}

function clear(store) {
  store.history = [];
}

module.exports = { record, depth, undo, clear };
