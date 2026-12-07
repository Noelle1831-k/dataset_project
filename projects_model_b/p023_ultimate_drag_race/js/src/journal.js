"use strict";

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(registry) {
    entries.push(registry.snapshot());
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps <= 0 || steps >= entries.length) {
      return false;
    }
    const target = entries[entries.length - 1 - steps];
    registry.restore(target);
    entries.splice(entries.length - steps, steps);
    return true;
  }

  return { clear, record, depth, rollback };
}

module.exports = { createJournal };
