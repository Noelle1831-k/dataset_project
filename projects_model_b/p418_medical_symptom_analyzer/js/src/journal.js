"use strict";

const { JOURNAL_CAP } = require("./domain");

function createJournal() {
  const frames = [];

  function depth() {
    return frames.length;
  }

  function record(registry) {
    frames.push(registry.snapshot());
    if (frames.length > JOURNAL_CAP) frames.shift();
  }

  function rollback(registry, steps) {
    if (frames.length === 0 || steps <= 0) return 0;
    const applied = Math.min(steps, frames.length);
    const frame = frames[frames.length - applied];
    frames.splice(frames.length - applied, applied);
    registry.restore(frame);
    return applied;
  }

  function clear() {
    frames.length = 0;
  }

  return { depth, record, rollback, clear };
}

module.exports = { createJournal };
