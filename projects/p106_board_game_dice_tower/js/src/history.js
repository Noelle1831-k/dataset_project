"use strict";

const storeModule = require("./store");

function push(state, kind, ref) {
  const snapshot = {
    kind: kind,
    ref: ref,
    sides: state.sides,
    dice: state.dice,
    levels: state.levels,
    rng: state.rng,
    nextId: state.nextId,
    count: state.rolls.length,
  };
  state.history.push(snapshot);
  if (state.history.length > storeModule.MAX_HISTORY) {
    state.history.shift();
  }
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const snapshot = state.history.pop();
  state.sides = snapshot.sides;
  state.dice = snapshot.dice;
  state.levels = snapshot.levels;
  state.rng = snapshot.rng;
  state.nextId = snapshot.nextId;
  if (snapshot.count < state.rolls.length) {
    state.rolls.splice(snapshot.count);
  }
  return snapshot;
}

function depth(state) {
  return state.history.length;
}

module.exports = { push, undo, depth };
