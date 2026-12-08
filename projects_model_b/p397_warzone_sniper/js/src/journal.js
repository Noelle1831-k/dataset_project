"use strict";

const MAX_SNAPSHOTS = 256;

function createJournal() {
  const entries = [];

  return {
    record(label, mission, registry) {
      if (entries.length >= MAX_SNAPSHOTS) {
        entries.shift();
      }
      entries.push({
        label,
        mission: Object.assign({}, mission),
        items: registry.snapshot(),
        added: registry.getAdded(),
        eliminated: registry.getEliminated(),
      });
    },
    undo() {
      if (entries.length === 0) {
        throw new Error("EMPTY_HISTORY");
      }
      return entries.pop();
    },
    depth() {
      return entries.length;
    },
  };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
