"use strict";
// Bounded snapshot journal that supports multi-level rewind.

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

function createJournal() {
  let frames = [];

  return {
    reset: (state) => {
      frames = [cloneState(state)];
    },
    commit: (state) => {
      frames.push(cloneState(state));
    },
    depth: () => Math.max(0, frames.length - 1),
    rollback: (steps) => {
      const history = Math.max(0, frames.length - 1);
      if (steps < 1 || steps > history) throw new Error("rollback");
      const target = frames.length - 1 - steps;
      const restored = cloneState(frames[target]);
      frames = frames.slice(0, target + 1);
      return { restored, history };
    },
  };
}

module.exports = { createJournal };
