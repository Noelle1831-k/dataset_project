"use strict";

const MAX_HISTORY = 200;

function createJournal() {
  const journal = { snapshots: [] };

  journal.reset = function reset() {
    journal.snapshots = [];
  };

  journal.record = function record(registry) {
    journal.snapshots.push(registry.snapshot());
    if (journal.snapshots.length > MAX_HISTORY) {
      journal.snapshots.shift();
    }
  };

  journal.rollback = function rollback(registry, steps) {
    if (steps <= 0 || steps > journal.snapshots.length) {
      return false;
    }
    const target = journal.snapshots.length - steps;
    registry.restore(journal.snapshots[target]);
    journal.snapshots.splice(target);
    return true;
  };

  journal.depth = function depth() {
    return journal.snapshots.length;
  };

  return journal;
}

module.exports = { createJournal, MAX_HISTORY };
