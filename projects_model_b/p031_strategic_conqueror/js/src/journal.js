"use strict";
// Bounded snapshot stack for deterministic campaign rewind.
const MAX_FRAMES = 128;

function createJournal(limit = MAX_FRAMES) {
  let frames = [];

  function clear() {
    frames = [];
  }

  function size() {
    return frames.length;
  }

  function record(frame) {
    if (frames.length >= limit) frames.shift();
    frames.push(frame);
  }

  function rewind(steps) {
    if (steps <= 0 || steps > frames.length) return null;
    const target = frames[frames.length - steps];
    frames.splice(frames.length - steps, steps);
    return target;
  }

  return { clear, size, record, rewind };
}

module.exports = { createJournal, MAX_FRAMES };
