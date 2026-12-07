"use strict";

const { ERR } = require("./lexer");

const JOURNAL_CAPACITY = 400;

function createJournal(capacity = JOURNAL_CAPACITY) {
  // Ordered pre-image log; rollback replays snapshots newest-first.
  const entries = [];

  function size() {
    return entries.length;
  }

  function record(label, snapshot) {
    entries.push({ label, snapshot });
    if (entries.length > capacity) {
      entries.shift();
    }
  }

  function revert(repo, count) {
    if (entries.length === 0) {
      return { reverted: 0, error: ERR.EMPTY };
    }
    let reverted = 0;
    while (reverted < count && entries.length > 0) {
      const entry = entries.pop();
      repo.restore(entry.snapshot);
      reverted += 1;
    }
    return { reverted, error: null };
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function lastLabel() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1].label;
  }

  return { size, record, revert, labels, lastLabel };
}

module.exports = { createJournal, JOURNAL_CAPACITY };
