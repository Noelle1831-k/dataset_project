"use strict";

const store = require("./store");

const MAX_HISTORY = 256;

function record(hist, state) {
  const snap = store.snapshot(state);
  hist.push(snap);
  while (hist.length > MAX_HISTORY) {
    hist.shift();
  }
}

function depth(hist) {
  return hist.length;
}

function undo(hist, state) {
  if (hist.length === 0) {
    return "ERR EMPTY";
  }
  const snap = hist.pop();
  store.restore(state, snap);
  return "OK UNDO " + state.tick;
}

function clear(hist) {
  while (hist.length > 0) {
    hist.pop();
  }
}

function peekTick(hist) {
  if (hist.length === 0) {
    return null;
  }
  return hist[hist.length - 1].tick;
}

module.exports = { MAX_HISTORY, record, depth, undo, clear, peekTick };
