"use strict";

function createJournal(capacity = 1000) {
  const entries = [];

  function record(snapshot) {
    entries.push(snapshot);
    if (entries.length > capacity) {
      entries.shift();
    }
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      return "EMPTY";
    }
    const target = entries[entries.length - steps];
    entries.splice(entries.length - steps, steps);
    registry.restore(target);
    return undefined;
  }

  function size() {
    return entries.length;
  }

  return { record, rollback, size };
}

module.exports = { createJournal };
