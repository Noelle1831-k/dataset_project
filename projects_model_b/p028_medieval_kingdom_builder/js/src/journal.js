"use strict";

const { cloneKingdom, JOURNAL_LIMIT } = require("./domain");

function createJournal(limit) {
  const capacity = limit === undefined ? JOURNAL_LIMIT : limit;
  const entries = [];
  return {
    record(kingdom) {
      entries.push(cloneKingdom(kingdom));
      if (entries.length > capacity) {
        entries.shift();
      }
    },
    size() {
      return entries.length;
    },
    restore(steps) {
      if (steps < 1 || steps > entries.length) {
        return null;
      }
      const target = entries[entries.length - steps];
      entries.splice(entries.length - steps, steps);
      return cloneKingdom(target);
    },
    clear() {
      entries.length = 0;
    },
  };
}

module.exports = { createJournal };
