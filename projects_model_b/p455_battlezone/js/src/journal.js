"use strict";

function createJournal(limit = 4096) {
  let frames = [];

  function clear() {
    frames = [];
  }

  function depth() {
    return frames.length;
  }

  function record(state) {
    frames.push(state);
    if (frames.length > limit) frames.shift();
  }

  function rewind(steps) {
    if (!Number.isInteger(steps) || steps < 1 || steps > frames.length) return null;
    const target = frames[frames.length - steps];
    frames.splice(frames.length - steps, steps);
    return target;
  }

  return { clear, depth, record, rewind };
}

module.exports = { createJournal };
