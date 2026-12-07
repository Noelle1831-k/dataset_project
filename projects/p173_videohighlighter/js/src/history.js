"use strict";

const st = require("./store");

const LIMIT = 100;

function newHistory() {
  return { snaps: [], dropped: 0 };
}

function depth(hist) {
  return hist.snaps.length;
}

function push(store, hist) {
  while (depth(hist) >= LIMIT) {
    hist.snaps.shift();
    hist.dropped += 1;
  }
  hist.snaps.push(st.snapshot(store));
  return depth(hist);
}

function cmdUndo(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  if (hist.snaps.length === 0) {
    return ["ERR EMPTY"];
  }
  const snap = hist.snaps.pop();
  st.restore(store, snap);
  return ["OK UNDO " + depth(hist)];
}

module.exports = {
  LIMIT: LIMIT,
  newHistory: newHistory,
  depth: depth,
  push: push,
  cmdUndo: cmdUndo
};
