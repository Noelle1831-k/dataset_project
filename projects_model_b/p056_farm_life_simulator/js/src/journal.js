"use strict";

const MAX_DEPTH = 96;

function createJournal() {
  const journal = { snapshots: [], note: "" };

  journal.reset = function reset(registry) {
    journal.snapshots = [registry.snapshot()];
    journal.note = "init";
  };

  journal.push = function push(registry) {
    journal.snapshots.push(registry.snapshot());
    if (journal.snapshots.length > MAX_DEPTH) {
      journal.snapshots.shift();
    }
    return journal.snapshots.length;
  };

  journal.depth = function depth() {
    return journal.snapshots.length;
  };

  journal.rollback = function rollback(registry, steps) {
    const depth = journal.snapshots.length;
    if (steps < 1 || steps >= depth) {
      return undefined;
    }
    const target = depth - 1 - steps;
    registry.restore(journal.snapshots[target]);
    journal.snapshots = journal.snapshots.slice(0, target + 1);
    journal.note = "rollback";
    return journal.snapshots.length;
  };

  return journal;
}

module.exports = { createJournal, MAX_DEPTH };
