"use strict";

const domain = require("./domain");

function createJournal() {
  const entries = [];

  return {
    record(kind, rid, before, revisionBefore) {
      entries.push({
        kind,
        rid,
        before: before === null ? null : domain.cloneRecipe(before),
        revisionBefore,
      });
    },
    depth() {
      return entries.length;
    },
    canRollback(steps) {
      return steps >= 1 && steps <= entries.length;
    },
    pop() {
      return entries.pop();
    },
    peekKind() {
      return entries.length === 0 ? null : entries[entries.length - 1].kind;
    },
    clear() {
      entries.length = 0;
    },
    kinds() {
      return entries.map((entry) => entry.kind);
    },
  };
}

module.exports = { createJournal };
