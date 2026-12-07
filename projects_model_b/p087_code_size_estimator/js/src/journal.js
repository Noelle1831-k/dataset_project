"use strict";

function createJournal(limit = 4096) {
  const entries = [];
  let replayed = 0;

  function record(id, before) {
    if (entries.length >= limit) entries.shift();
    entries.push({ id, before });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.id, entry.before);
      applied += 1;
    }
    replayed += applied;
    return applied;
  }

  function clear() {
    entries.length = 0;
  }

  return { record, depth, rollback, clear, replayed: () => replayed };
}

module.exports = { createJournal };
