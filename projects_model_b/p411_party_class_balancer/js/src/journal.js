"use strict";

// Snapshot history used for deterministic multi-step rollbacks.
function createJournal() {
  const entries = [];

  function record(registry, label) {
    entries.push({ state: registry.snapshot(), label });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, amount) {
    if (entries.length === 0) {
      return 0;
    }
    const applied = Math.min(amount, entries.length);
    const target = entries[entries.length - applied].state;
    registry.restore(target);
    entries.splice(entries.length - applied, applied);
    return applied;
  }

  function labels() {
    return entries.map((recorded) => recorded.label);
  }

  return { record, depth, rollback, labels };
}

module.exports = { createJournal };
