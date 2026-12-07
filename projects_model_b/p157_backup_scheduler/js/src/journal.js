"use strict";

// Transaction history with snapshot recording and backwards replay.
const MAX_HISTORY = 4096;

function createJournal(limit) {
  const capacity = limit === undefined ? MAX_HISTORY : limit;
  const entries = [];

  return {
    record(op, rows) {
      if (entries.length >= capacity) entries.shift();
      entries.push({ op: op, rows: rows });
    },
    depth() {
      return entries.length;
    },
    replay(steps) {
      const from = entries.length - steps;
      const rows = entries[from].rows;
      entries.splice(from, steps);
      return rows;
    },
    tally() {
      const counts = {};
      for (const entry of entries) {
        counts[entry.op] = (counts[entry.op] === undefined ? 0 : counts[entry.op]) + 1;
      }
      return counts;
    },
    lastOp() {
      return entries.length === 0 ? "none" : entries[entries.length - 1].op;
    },
    peek() {
      return entries.length === 0 ? null : entries[entries.length - 1];
    },
  };
}

module.exports = { MAX_HISTORY, createJournal };
