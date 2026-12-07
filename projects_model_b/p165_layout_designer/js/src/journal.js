"use strict";

function createJournal(initialState) {
  const frames = [["init", new Map(initialState)]];

  function record(label, state) {
    frames.push([label, new Map(state)]);
  }

  function depth() {
    return frames.length - 1;
  }

  function labels() {
    return frames.slice(1).map(([label]) => label);
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > depth()) return 0;
    const target = frames.length - 1 - steps;
    registry.restore(frames[target][1]);
    frames.length = target + 1;
    return steps;
  }

  function replay(registry) {
    registry.restore(frames[0][1]);
    frames.length = 1;
    return 0;
  }

  return { record, depth, labels, rollback, replay };
}

module.exports = { createJournal };
