"use strict";

function createJournal() {
  const entries = [];

  function recordAdd(ident) {
    entries.push({ kind: "add", id: ident });
  }

  function recordBefore(entity) {
    entries.push({ kind: "before", entity });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.kind === "add") registry.discard(entry.id);
      else registry.put(entry.entity);
      applied += 1;
    }
    return applied;
  }

  function clear() {
    entries.length = 0;
  }

  return { recordAdd, recordBefore, size, rollback, clear };
}

module.exports = { createJournal };
