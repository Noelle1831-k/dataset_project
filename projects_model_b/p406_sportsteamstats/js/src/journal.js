"use strict";

function createJournal() {
  const entries = [];

  function capture(snapshot) {
    entries.push(snapshot);
  }

  function depth() {
    return entries.length;
  }

  function canRollback(steps) {
    return steps > 0 && steps <= entries.length;
  }

  function unwind(steps) {
    const start = entries.length - steps;
    const snapshot = entries[start];
    entries.length = start;
    return snapshot;
  }

  function clear() {
    entries.length = 0;
  }

  return { capture, depth, canRollback, unwind, clear };
}

module.exports = { createJournal };
