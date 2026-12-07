"use strict";

const { SNAPSHOT_DEPTH } = require("./lexer");

function createJournal() {
  const entries = [];
  let totalRecords = 0;
  let totalRollbacks = 0;

  return {
    entries,

    record(verb, registry) {
      entries.push({ verb, state: registry.clone() });
      totalRecords += 1;
      while (entries.length > SNAPSHOT_DEPTH) {
        entries.shift();
      }
    },

    depth() {
      return entries.length;
    },

    counters() {
      return { records: totalRecords, rollbacks: totalRollbacks };
    },

    rollback(steps) {
      if (steps < 1 || steps > entries.length) {
        return null;
      }
      const keep = entries.length - steps;
      const restored = entries[keep].state;
      entries.length = keep;
      totalRollbacks += 1;
      return restored;
    },
  };
}

module.exports = { createJournal };
