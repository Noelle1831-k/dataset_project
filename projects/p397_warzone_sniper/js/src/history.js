"use strict";

const store = require("./store");

function clear(snapshots) {
  snapshots.splice(0, snapshots.length);
}

function record(snapshots, state) {
  if (snapshots.length >= store.MAX_HISTORY) {
    snapshots.shift();
  }
  snapshots.push(store.cloneState(state));
}

function depth(snapshots) {
  return snapshots.length;
}

function restore(snapshots, state, steps) {
  if (steps < 1 || steps > snapshots.length) {
    return false;
  }
  for (let count = 0; count < steps; count += 1) {
    const snapshot = snapshots.pop();
    for (const key of Object.keys(state)) {
      delete state[key];
    }
    Object.assign(state, snapshot);
  }
  return true;
}

module.exports = { clear, record, depth, restore };
