"use strict";

// Fixed-capacity snapshot journal enabling multi-step rollbacks.

const { JOURNAL_CAP } = require("./domain");

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(snapshot) {
    if (entries.length >= JOURNAL_CAP) entries.shift();
    entries.push(snapshot);
  }

  function available() {
    return entries.length;
  }

  function readBack(steps) {
    if (steps <= 0 || steps > entries.length) return null;
    return entries[entries.length - steps];
  }

  function discard(steps) {
    if (steps <= 0 || steps > entries.length) return;
    entries.splice(entries.length - steps, steps);
  }

  return { clear, record, available, readBack, discard };
}

function applyRollback(registry, journal, n) {
  const avail = journal.available();
  if (n > avail) {
    return "ERR ROLLBACK_RANGE n=" + n + " available=" + avail;
  }
  const snap = journal.readBack(n);
  if (snap === null) {
    return "ERR ROLLBACK_RANGE n=" + n + " available=" + avail;
  }
  registry.restore(snap);
  journal.discard(n);
  return "OK ROLLBACK n=" + n + " reverted=" + n + " turns=" + registry.player.turns;
}

module.exports = { createJournal, applyRollback };
