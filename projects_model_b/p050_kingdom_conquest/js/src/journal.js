"use strict";

const domain = require("./domain");

function createJournal(limit = 200) {
  const entries = [];

  return {
    record(op, state) {
      if (entries.length >= limit) entries.shift();
      entries.push({ op, snapshot: domain.cloneState(state) });
    },

    depth() {
      return entries.length;
    },

    rollback() {
      if (entries.length === 0) return null;
      const entry = entries.pop();
      entry.snapshot.undos += 1;
      return { op: entry.op, snapshot: entry.snapshot };
    },

    replayLabels() {
      return entries.map((entry) => entry.op);
    },

    lastSnapshot() {
      if (entries.length === 0) return null;
      return domain.cloneState(entries[entries.length - 1].snapshot);
    },

    clear() {
      entries.length = 0;
    },

    restore(snapshot) {
      return domain.cloneState(snapshot);
    },
  };
}

module.exports = { createJournal };
