"use strict";

const MAX_HISTORY = 32;

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal(limit = MAX_HISTORY) {
  let frames = [];

  return {
    reset() {
      frames = [];
    },
    count() {
      return frames.length;
    },
    capture(snapshot) {
      if (frames.length >= limit) frames.shift();
      frames.push(snapshot);
    },
    undo(steps) {
      if (steps < 1 || steps > frames.length) throw new JournalError("HISTORY");
      let target = null;
      for (let i = 0; i < steps; i += 1) target = frames.pop();
      return target;
    },
  };
}

module.exports = { MAX_HISTORY, JournalError, createJournal };
