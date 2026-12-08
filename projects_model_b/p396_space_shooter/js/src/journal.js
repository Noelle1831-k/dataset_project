"use strict";

function createJournal(capacity = 128) {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(snapshot) {
    if (entries.length >= capacity) {
      entries.shift();
    }
    entries.push(snapshot);
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      return false;
    }
    let chosen = null;
    for (let count = 0; count < steps; count += 1) {
      chosen = entries.pop();
    }
    registry.restore(chosen);
    return true;
  }

  function depth() {
    return entries.length;
  }

  return { clear, record, rollback, depth };
}

module.exports = { createJournal };
