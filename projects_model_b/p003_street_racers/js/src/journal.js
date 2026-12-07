"use strict";

const JOURNAL_LIMIT = 64;

function createJournal() {
  let snapshots = [];

  function clear() {
    snapshots = [];
  }

  function size() {
    return snapshots.length;
  }

  function record(label, state) {
    if (snapshots.length >= JOURNAL_LIMIT) snapshots.shift();
    snapshots.push({ label, state });
  }

  function undo(registry) {
    if (snapshots.length === 0) return null;
    const entry = snapshots.pop();
    registry.restore(entry.state);
    return entry.label;
  }

  return { clear, size, record, undo };
}

module.exports = { createJournal, JOURNAL_LIMIT };
