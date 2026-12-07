"use strict";

function createJournal() {
  const entries = [];

  function push(kind, id, oldRecord) {
    entries.push({ kind, id, old: oldRecord });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let actual = 0;
    while (actual < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.old === null) {
        registry.discard(entry.id);
      } else {
        registry.put(entry.old);
      }
      actual += 1;
    }
    return actual;
  }

  return { push, depth, rollback };
}

module.exports = { createJournal };
