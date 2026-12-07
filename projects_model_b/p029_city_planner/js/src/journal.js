"use strict";

// Bounded transaction history for exact multi-step rollback.
const MAX_SNAPSHOTS = 50;

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function record(snapshot, label) {
    entries.push({ label, state: snapshot });
    if (entries.length > MAX_SNAPSHOTS) {
      entries.shift();
    }
  }

  function count() {
    return entries.length;
  }

  function canRollback(amount) {
    return amount >= 1 && amount <= entries.length;
  }

  function popLast() {
    if (entries.length === 0) return null;
    return entries.pop().state;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  return { clear, record, count, canRollback, popLast, labels };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
