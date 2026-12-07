"use strict";
const { clonePlayer } = require("./domain");

function createJournal() {
  let snapshots = [];

  function copyState(state) {
    return { budget: state.budget, players: state.players.map((p) => clonePlayer(p)) };
  }

  function size() {
    return snapshots.length;
  }

  function reset(state) {
    snapshots = [copyState(state)];
  }

  function record(state) {
    snapshots.push(copyState(state));
    return snapshots.length - 1;
  }

  function depth() {
    return snapshots.length === 0 ? 0 : snapshots.length - 1;
  }

  function rollback(steps) {
    if (steps < 1 || steps > depth()) {
      return null;
    }
    const target = snapshots.length - 1 - steps;
    const restored = copyState(snapshots[target]);
    snapshots = snapshots.slice(0, target + 1);
    return restored;
  }

  return { size, reset, record, depth, rollback };
}

module.exports = { createJournal };
