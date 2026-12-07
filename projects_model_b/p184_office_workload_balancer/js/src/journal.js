"use strict";

const { makeError } = require("./lexer");
const JOURNAL_LIMIT = 1000;

/** Chronological snapshot journal with bounded rollback replay. */
function createJournal(registry, limit = JOURNAL_LIMIT) {
  const snapshots = [];

  function record() {
    if (snapshots.length >= limit) snapshots.shift();
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps) {
    if (steps < 1 || steps > snapshots.length) throw makeError("RANGE");
    const index = snapshots.length - steps;
    registry.restore(snapshots[index]);
    snapshots.splice(index, snapshots.length - index);
    const totals = registry.counts();
    return [`OK ROLLBACK steps=${steps} employees=${totals.employees} tasks=${totals.tasks} depth=${snapshots.length}`];
  }

  return { record, depth, rollback };
}

module.exports = { createJournal, JOURNAL_LIMIT };
