"use strict";

function createJournal(limit = 256) {
  const entries = [];
  return {
    push(snapshot) {
      entries.push(snapshot);
      if (entries.length > limit) entries.shift();
    },
    pop() {
      return entries.length ? entries.pop() : null;
    },
    depth() {
      return entries.length;
    },
    clear() {
      entries.length = 0;
    },
  };
}

module.exports = { createJournal };
