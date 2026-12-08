"use strict";

function createJournal() {
  const entries = [];

  function record(registry) {
    entries.push(registry.snapshot());
  }

  function depth() {
    return entries.length;
  }

  function undo(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      return false;
    }
    for (let index = 0; index < steps; index += 1) {
      const snapshot = entries.pop();
      registry.restore(snapshot);
    }
    return true;
  }

  function clear() {
    entries.length = 0;
  }

  function size() {
    return entries.length;
  }

  function newest() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1];
  }

  return {
    record,
    depth,
    undo,
    clear,
    size,
    newest
  };
}

module.exports = { createJournal };
