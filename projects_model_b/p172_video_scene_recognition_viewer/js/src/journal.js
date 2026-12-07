"use strict";

function createJournal() {
  const frames = [];

  function record(action, registry) {
    frames.push({ action, state: registry.snapshot() });
  }

  function depth() {
    return frames.length;
  }

  function rewind(registry, steps) {
    let applied = 0;
    while (applied < steps && frames.length > 0) {
      const frame = frames.pop();
      registry.restore(frame.state);
      applied += 1;
    }
    return applied;
  }

  function lastAction() {
    if (frames.length === 0) {
      return "NONE";
    }
    return frames[frames.length - 1].action;
  }

  return { record, depth, rewind, lastAction };
}

module.exports = { createJournal };
