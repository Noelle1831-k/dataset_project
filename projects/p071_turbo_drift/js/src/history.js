"use strict";

const { inRange, parseIntStrict } = require("./parser");

function recordDrift(store, car) {
  const snapshot = store.makeSnapshot(car);
  store.pushSnapshot(snapshot);
  return snapshot;
}

function undoDepth(store) {
  return store.history.length;
}

function cmdUndo(tokens, store) {
  if (!store.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const count = parseIntStrict(tokens[1]);
  if (!inRange(count, 1, 100)) {
    return "ERR ARG";
  }
  const depth = undoDepth(store);
  if (count > depth) {
    return "ERR UNDO";
  }
  for (let step = 0; step < count; step += 1) {
    const snapshot = store.history.pop();
    store.restore(snapshot);
  }
  return `OK UNDO n=${count} seq=${store.seq} pos=${store.pos} score=${store.score}`;
}

module.exports = { recordDrift, undoDepth, cmdUndo };
