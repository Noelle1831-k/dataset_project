"use strict";

const store = require("./store");

function record(state, history) {
  history.push(store.snapshot(state));
  if (history.length > store.MAX_HISTORY) {
    history.shift();
  }
}

function drop(history) {
  if (history.length > 0) {
    history.pop();
  }
}

function depth(history) {
  return history.length;
}

function peekTick(history) {
  if (history.length === 0) {
    return -1;
  }
  return history[history.length - 1].tick;
}

function undoSteps(state, history, steps) {
  let done = 0;
  while (done < steps && history.length > 0) {
    const snap = history.pop();
    store.restore(state, snap);
    done += 1;
  }
  if (done === 0) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + done + " " + state.tick;
}

module.exports = { record, drop, depth, peekTick, undoSteps };
