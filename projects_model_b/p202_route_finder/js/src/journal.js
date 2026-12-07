"use strict";
const domain = require("./domain");

const MAX_HISTORY = 1024;

// Bounded mutation journal storing inverse information, newest at the end.
function createJournal() {
  const entries = [];

  function append(kind, road) {
    if (entries.length >= MAX_HISTORY) entries.shift();
    entries.push({ kind, road: domain.cloneRoad(road) });
  }

  return {
    size() {
      return entries.length;
    },
    recordAdd(road) {
      append("add", road);
    },
    recordRemove(road) {
      append("remove", road);
    },
    recordUpdate(road) {
      append("update", road);
    },
    rewind(count) {
      if (entries.length === 0) return { error: "EMPTY_JOURNAL", entries: [] };
      if (count > entries.length) {
        return { error: "ROLLBACK_RANGE", entries: [] };
      }
      const undone = [];
      for (let i = 0; i < count; i += 1) undone.push(entries.pop());
      return { error: null, entries: undone };
    },
  };
}

module.exports = { createJournal };
