"use strict";

const { cloneChord } = require("./domain");

function createJournal() {
  let snapshots = [];

  function copyState(state) {
    return state.map((chord) => cloneChord(chord));
  }

  function reset(initial) {
    snapshots = [copyState(initial)];
  }

  function commit(state) {
    snapshots.push(copyState(state));
  }

  function depth() {
    return Math.max(0, snapshots.length - 1);
  }

  function rollback(registry, steps) {
    const target = snapshots.length - 1 - steps;
    if (target < 0) {
      return null;
    }
    const state = copyState(snapshots[target]);
    snapshots = snapshots.slice(0, target + 1);
    registry.restore(state);
    return registry.count();
  }

  return { reset, commit, depth, rollback };
}

module.exports = { createJournal };
