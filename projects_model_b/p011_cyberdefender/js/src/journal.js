"use strict";

const { cloneThreat } = require("./domain");

function createJournal() {
  const entries = [];

  return {
    recordRestore(previous) {
      entries.push({ kind: "restore", id: previous.id, previous: cloneThreat(previous) });
    },

    recordDelete(previous) {
      entries.push({ kind: "delete", id: previous.id, previous: cloneThreat(previous) });
    },

    depth() {
      return entries.length;
    },

    rollback(registry, count) {
      let applied = 0;
      while (applied < count && entries.length > 0) {
        const entry = entries.pop();
        if (entry.kind === "restore" && entry.previous !== undefined) {
          registry.put(cloneThreat(entry.previous));
        } else {
          registry.remove(entry.id);
        }
        applied += 1;
      }
      return { applied: applied, remaining: entries.length };
    }
  };
}

module.exports = { createJournal };
