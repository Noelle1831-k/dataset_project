"use strict";

const { cloneFilters } = require("./store");
const MAX_HISTORY = 64;

function newHistory() {
  return [];
}

function historyPush(history, store) {
  if (history.length >= MAX_HISTORY) {
    history.shift();
  }
  history.push(cloneFilters(store));
}

function historyCount(history) {
  return history.length;
}

function historyUndo(history, store) {
  if (history.length === 0) {
    return null;
  }
  const snapshot = history.pop();
  store.length = 0;
  for (let idx = 0; idx < snapshot.length; idx += 1) {
    store.push(snapshot[idx]);
  }
  return history.length;
}

module.exports = {
  MAX_HISTORY,
  newHistory,
  historyPush,
  historyCount,
  historyUndo,
};
