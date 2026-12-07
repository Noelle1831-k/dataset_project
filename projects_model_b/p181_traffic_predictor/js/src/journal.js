"use strict";

function createJournal() {
  const frames = [];

  function record(snapshot) {
    frames.push(snapshot);
  }

  function depth() {
    return frames.length;
  }

  function rollback(steps) {
    if (steps <= 0) {
      return { target: null, count: 0 };
    }
    if (frames.length === 0) {
      return { target: null, count: 0 };
    }
    const count = Math.min(steps, frames.length);
    const target = frames[frames.length - count];
    frames.splice(frames.length - count, count);
    return { target, count };
  }

  function clear() {
    frames.length = 0;
  }

  return { record, depth, rollback, clear };
}

module.exports = { createJournal };
