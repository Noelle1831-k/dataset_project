"use strict";

function createJournal() {
  const entries = [];

  function record(transaction) {
    entries.push(transaction);
  }

  function depth() {
    return entries.length;
  }

  function popLast() {
    return entries.length === 0 ? null : entries.pop();
  }

  function clear() {
    entries.length = 0;
  }

  function snapshotIds(count) {
    const safe = count < 0 ? 0 : count;
    return entries.slice(-safe).map((entry) => entry.pid);
  }

  return { record, depth, popLast, clear, snapshotIds };
}

module.exports = { createJournal };
