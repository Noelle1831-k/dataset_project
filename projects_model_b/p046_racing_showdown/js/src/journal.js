"use strict";

function cloneState(state) {
  return {
    config: { track: state.config.track, laps: state.config.laps, surface: state.config.surface },
    cars: state.cars.map((car) => ({ ...car })),
    tick: state.tick,
    finishOrder: state.finishOrder.slice(),
  };
}

function createJournal(limit = 50) {
  const snapshots = [];

  function push(state) {
    if (snapshots.length >= limit) {
      snapshots.shift();
    }
    snapshots.push(cloneState(state));
  }

  function undo(steps) {
    if (steps < 1 || steps > limit || snapshots.length < steps) {
      return { state: null, code: "NO_HISTORY" };
    }
    let restored = null;
    for (let index = 0; index < steps; index += 1) {
      restored = snapshots.pop();
    }
    return { state: restored, code: null };
  }

  function depth() {
    return snapshots.length;
  }

  function clear() {
    snapshots.length = 0;
  }

  function pop() {
    return snapshots.length > 0 ? snapshots.pop() : null;
  }

  return { push, undo, depth, clear, pop };
}

module.exports = { createJournal, cloneState };
