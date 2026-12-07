"use strict";

const { LexError } = require("./lexer");

const MAX_SNAPSHOTS = 256;

function createJournal() {
  const frames = [];

  function clear() {
    frames.length = 0;
  }

  function depth() {
    return frames.length;
  }

  function record(registry) {
    frames.push(registry.snapshot());
    if (frames.length > MAX_SNAPSHOTS) frames.shift();
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > 12) throw new LexError("BAD_ARG");
    if (steps > frames.length) throw new LexError("NOT_FOUND");
    let restored = 0;
    while (restored < steps) {
      const state = frames.pop();
      registry.restore(state);
      restored += 1;
    }
    return restored;
  }

  function usage() {
    return frames.filter((frame) => frame.initialized).length;
  }

  return { clear, depth, record, rollback, usage };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
