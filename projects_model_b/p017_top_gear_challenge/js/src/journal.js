"use strict";

const { SNAPSHOT_LIMIT } = require("./domain");

function createJournal() {
  const entries = [];

  return {
    clear() {
      entries.length = 0;
    },
    push(snap) {
      if (entries.length >= SNAPSHOT_LIMIT) {
        entries.shift();
      }
      entries.push(snap);
    },
    size() {
      return entries.length;
    },
    takeBack(count) {
      if (count > entries.length) {
        return null;
      }
      const picked = [];
      for (let i = 0; i < count; i += 1) {
        picked.push(entries.pop());
      }
      return picked;
    },
    describe() {
      return "JOURNAL depth=" + String(entries.length) + " limit=" + String(SNAPSHOT_LIMIT);
    },
  };
}

module.exports = { createJournal };
