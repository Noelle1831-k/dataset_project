"use strict";

function createJournal() {
  const entries = [];

  return {
    clear() {
      entries.length = 0;
    },
    record(label, registry) {
      entries.push({ label, snapshot: registry.snapshot() });
    },
    rollback(registry, steps) {
      if (entries.length === 0) return { error: "ERR EMPTY", depth: 0 };
      if (steps > entries.length) return { error: "ERR RANGE", depth: 0 };
      const chosen = entries[entries.length - steps];
      registry.restore(chosen.snapshot);
      entries.splice(entries.length - steps, steps);
      return { error: null, depth: entries.length };
    },
    depth() { return entries.length; },
  };
}

module.exports = { createJournal };
