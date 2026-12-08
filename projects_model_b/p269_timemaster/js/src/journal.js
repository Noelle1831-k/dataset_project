"use strict";

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function length() {
    return entries.length;
  }

  function recordAdd(tid) {
    entries.push({ kind: "add", tid });
  }

  function recordProgress(tid, previous) {
    entries.push({ kind: "progress", tid, previous });
  }

  function recordRemove(task, index) {
    entries.push({ kind: "remove", task, index });
  }

  function rollback(registry, steps) {
    for (let count = 0; count < steps; count += 1) {
      const entry = entries.pop();
      if (entry.kind === "add") {
        const task = registry.find(entry.tid);
        if (task !== undefined) registry.remove(task);
      } else if (entry.kind === "progress") {
        const task = registry.find(entry.tid);
        if (task !== undefined) task.progress = entry.previous;
      } else {
        registry.insert(entry.index, entry.task);
      }
    }
  }

  return {
    clear, length, recordAdd, recordProgress, recordRemove, rollback,
  };
}

module.exports = { createJournal };
