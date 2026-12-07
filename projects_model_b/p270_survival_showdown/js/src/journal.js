"use strict";
const MAX_SNAPSHOTS = 1100;

function cloneState(state) {
  return {
    player: { ...state.player },
    enemies: state.enemies.map((enemy) => ({ ...enemy })),
    score: state.score,
    kills: state.kills,
    tick: state.tick,
  };
}

function createJournal() {
  const snapshots = [];

  function record(state) {
    if (snapshots.length >= MAX_SNAPSHOTS) {
      return "CAP";
    }
    snapshots.push(cloneState(state));
    return null;
  }

  function depth() {
    return snapshots.length;
  }

  function canRollback(steps) {
    return steps >= 1 && steps < snapshots.length;
  }

  function rollback(steps) {
    if (!canRollback(steps)) {
      return null;
    }
    const index = snapshots.length - 1 - steps;
    const state = cloneState(snapshots[index]);
    snapshots.length = index + 1;
    return state;
  }

  return { record, depth, canRollback, rollback };
}

module.exports = { createJournal };
