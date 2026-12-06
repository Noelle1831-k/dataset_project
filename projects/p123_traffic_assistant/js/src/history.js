"use strict";

const { cloneRoad, removeRoad, storeRoad } = require("./store");

const MAX_HISTORY = 2000;

function record(state, kind, roadId, before) {
  state.history.push({
    kind: kind,
    id: roadId,
    before: cloneRoad(before),
  });
  if (state.history.length > MAX_HISTORY) {
    state.history.shift();
  }
}

function undoLast(state) {
  if (state.history.length === 0) {
    return "ERR NO_UNDO";
  }
  const entry = state.history.pop();
  if (entry.kind === "ROAD") {
    removeRoad(state, entry.id);
  } else if (entry.before !== null) {
    storeRoad(state, cloneRoad(entry.before));
  }
  return "OK UNDO " + entry.kind + " " + entry.id;
}

module.exports = { MAX_HISTORY, record, undoLast };
