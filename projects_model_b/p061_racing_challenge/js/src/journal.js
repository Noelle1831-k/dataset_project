"use strict";

const { cloneRacer } = require("./domain");

function createJournal() {
  // Each frame is the state immediately before one successful mutation.
  const frames = [];

  function record(racers, tick) {
    const copied = [];
    for (const racer of racers) {
      copied.push(cloneRacer(racer));
    }
    frames.push({ racers: copied, tick });
  }

  function size() {
    return frames.length;
  }

  function restore(steps) {
    if (steps < 1 || steps > frames.length) {
      throw new Error("rollback range");
    }
    const frame = frames[frames.length - steps];
    frames.splice(frames.length - steps, steps);
    return frame;
  }

  function clear() {
    frames.length = 0;
  }

  return { record, size, restore, clear };
}

module.exports = { createJournal };
