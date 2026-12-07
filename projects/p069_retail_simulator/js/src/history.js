"use strict";

const { MAX_HISTORY } = require("./parser");
const { makeSnapshot, restoreSnapshot } = require("./store");

function trimHistory(history) {
  while (history.length >= MAX_HISTORY) {
    history.shift();
  }
}

function recordSnapshot(store) {
  if (!store.ready) {
    return;
  }
  trimHistory(store.history);
  store.history.push(makeSnapshot(store));
}

function historyDepth(store) {
  let depth = 0;
  for (const unused of store.history) {
    depth += 1;
  }
  return depth;
}

function undoLast(store, count) {
  const depth = historyDepth(store);
  if (count < 1 || count > depth) {
    return "ERR_HISTORY";
  }
  let reverted = 0;
  while (reverted < count) {
    const snap = store.history.pop();
    restoreSnapshot(store, snap);
    reverted += 1;
  }
  return "";
}

module.exports = { trimHistory, recordSnapshot, historyDepth, undoLast };
