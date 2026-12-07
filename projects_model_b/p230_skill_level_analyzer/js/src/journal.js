"use strict";

// Ordered pre-mutation snapshots used for transactional replay.
function createJournal(limit = 100) {
  const entries = [];

  function record(registry, label) {
    entries.push({ label, state: registry.snapshot() });
    if (entries.length > limit) entries.shift();
  }

  function depth() {
    return entries.length;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) return false;
    const pivot = entries.length - steps;
    registry.restore(entries[pivot].state);
    entries.splice(pivot, entries.length - pivot);
    return true;
  }

  function clear() {
    entries.splice(0, entries.length);
  }

  return { record, depth, labels, rollback, clear };
}

module.exports = { createJournal };
