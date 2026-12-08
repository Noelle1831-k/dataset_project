"use strict";

const MAX_DEPTH = 64;

function createJournal(maxDepth = MAX_DEPTH) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(state) {
    entries.push(state);
    if (entries.length > maxDepth) {
      entries.shift();
    }
  }

  function undo(steps) {
    const taken = [];
    let remaining = steps;
    while (remaining > 0 && entries.length > 0) {
      taken.push(entries.pop());
      remaining -= 1;
    }
    return { snapshots: taken, undone: taken.length };
  }

  function clear() {
    entries.length = 0;
  }

  return { depth, record, undo, clear };
}

module.exports = { MAX_DEPTH, createJournal };
