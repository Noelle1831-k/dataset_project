"use strict";

const { taskFromSnapshot } = require("./domain");

function createJournal() {
  const entries = [];

  function record(kind, tid, before) {
    entries.push({ kind: kind, tid: tid, before: before });
  }

  function size() {
    return entries.length;
  }

  function restore(registry, entry) {
    if (entry.before === null) {
      registry.remove(entry.tid);
      return;
    }
    registry.replace(taskFromSnapshot(entry.before));
  }

  function rollback(registry, requested) {
    let applied = 0;
    while (applied < requested && entries.length > 0) {
      const entry = entries.pop();
      restore(registry, entry);
      applied += 1;
    }
    return applied;
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
