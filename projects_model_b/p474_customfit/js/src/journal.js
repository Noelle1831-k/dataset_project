"use strict";

const CAPACITY = 64;

function createJournal() {
  const entries = [];

  function record(repo, label) {
    entries.push({ label, snapshot: repo.snapshot() });
    if (entries.length > CAPACITY) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function rollback(repo, steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const target = entries.length - steps;
    repo.restore(entries[target].snapshot);
    entries.splice(target);
    return steps;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
