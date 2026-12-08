"use strict";

function createJournal() {
  const entries = [];

  function record(operation, registry) {
    entries.push({ operation, state: registry.snapshot() });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.state);
      applied += 1;
    }
    return applied;
  }

  function operations() {
    return entries.slice(-8).map((entry) => entry.operation);
  }

  return { record, depth, rollback, operations };
}

module.exports = { createJournal };
