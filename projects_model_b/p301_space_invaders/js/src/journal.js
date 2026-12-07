"use strict";

function cloneFrame(frame) {
  return {
    state: { ...frame.state },
    registry: {
      nextId: frame.registry.nextId,
      rows: frame.registry.rows.map((row) => ({ ...row })),
    },
  };
}

function createJournal() {
  let frames = [];

  function reset(frame) {
    frames = [cloneFrame(frame)];
  }

  function capture(frame) {
    frames.push(cloneFrame(frame));
  }

  function depth() {
    return frames.length;
  }

  function rollback(steps) {
    if (steps < 1 || steps >= frames.length) {
      return undefined;
    }
    frames.splice(frames.length - steps, steps);
    return cloneFrame(frames[frames.length - 1]);
  }

  return { reset, capture, depth, rollback };
}

module.exports = { createJournal };
