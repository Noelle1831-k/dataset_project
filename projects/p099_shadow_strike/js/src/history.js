"use strict";

const store = require("./store");
const { CommandError } = require("./parser");

const MAX_HISTORY = 128;

function capture(state) {
  const targets = new Map();
  for (const [tid, target] of state.targets) {
    targets.set(tid, store.copyTarget(target));
  }
  return {
    targets,
    score: state.score,
    alert: state.alert,
    turn: state.turn,
    combo: state.combo,
  };
}

function push(history, state) {
  history.push(capture(state));
  if (history.length > MAX_HISTORY) {
    history.shift();
  }
}

function undo(history, state) {
  if (history.length === 0) {
    throw new CommandError("NO_HISTORY");
  }
  const snapshot = history.pop();
  state.targets = snapshot.targets;
  state.score = snapshot.score;
  state.alert = snapshot.alert;
  state.turn = snapshot.turn;
  state.combo = snapshot.combo;
  return history.length;
}

function clear(history) {
  history.length = 0;
}

module.exports = { MAX_HISTORY, capture, push, undo, clear };
