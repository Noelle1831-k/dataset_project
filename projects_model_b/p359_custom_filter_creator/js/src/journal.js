"use strict";

const JOURNAL_LIMIT = 200;

function createJournal(limit = JOURNAL_LIMIT) {
  // Bounded stack of registry snapshots recorded before each mutation.
  const entries = [];
  let totalCaptures = 0;

  function capture(registry) {
    entries.push(registry.snapshot());
    totalCaptures += 1;
    while (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function rollback(steps, registry) {
    let undone = 0;
    while (undone < steps && entries.length > 0) {
      const snapshot = entries.pop();
      registry.restore(snapshot);
      undone += 1;
    }
    return undone;
  }

  function clear() {
    entries.length = 0;
  }

  function describe() {
    return `depth=${entries.length} captures=${totalCaptures}`;
  }

  return { capture, depth, rollback, clear, describe };
}

module.exports = { createJournal, JOURNAL_LIMIT };
