"use strict";

function createJournal(limit = 10000) {
  const frames = [];

  function record(label, snapshot) {
    frames.push({ label, snapshot });
    if (frames.length > limit) {
      frames.shift();
    }
  }

  function available() {
    return frames.length;
  }

  function rewind(steps, registry) {
    let actual = 0;
    while (actual < steps && frames.length > 0) {
      const frame = frames.pop();
      registry.restore(frame.snapshot);
      actual += 1;
    }
    return actual;
  }

  function labels() {
    return frames.map((frame) => frame.label);
  }

  return { record, available, rewind, labels };
}

module.exports = { createJournal };
