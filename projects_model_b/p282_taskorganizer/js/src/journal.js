"use strict";
// Full-state snapshot log with deterministic rollback.
const { DomainError } = require("./domain");

function createJournal() {
  const snapshots = [];
  return {
    record(registry, label) {
      snapshots.push({ label, state: registry.clone() });
    },
    depth() {
      return snapshots.length;
    },
    rollback(steps) {
      const index = snapshots.length - 1 - steps;
      if (index < 0) throw new DomainError("RANGE");
      const state = snapshots[index].state.clone();
      snapshots.splice(index + 1);
      return state;
    },
    lastLabel() {
      return snapshots.length ? snapshots[snapshots.length - 1].label : "none";
    },
    labels() {
      return snapshots.map((entry) => entry.label);
    },
    canRollback(steps) {
      return steps > 0 && steps < snapshots.length;
    }
  };
}

function createEngineJournal(registry) {
  const journal = createJournal();
  journal.record(registry, "init");
  return journal;
}

module.exports = { createJournal, createEngineJournal };
