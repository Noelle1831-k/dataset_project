"use strict";

const MAX_FRAMES = 256;

function createJournal(registry, limit = MAX_FRAMES) {
  let frames = [];
  let appliedTotal = 0;

  function record(label) {
    frames.push(registry.snapshot());
    appliedTotal += 1;
    if (frames.length > limit) frames.shift();
    return frames.length;
  }

  function available() {
    return frames.length;
  }

  function rollback(steps) {
    if (steps < 1 || frames.length === 0 || steps > frames.length) return null;
    const target = frames.length - steps - 1;
    const snapshotState = target >= 0 ? frames[target] : {};
    frames = frames.slice(0, target + 1);
    registry.restore(snapshotState);
    return frames.length;
  }

  function reset() {
    frames = [];
  }

  function depth() {
    return frames.length;
  }

  return { record, available, rollback, reset, depth, applied: () => appliedTotal };
}

module.exports = { createJournal, MAX_FRAMES };
