"use strict";
const JOURNAL_LIMIT = 64;

function createJournal(limit) {
  const snapshots = [];
  const bound = limit || JOURNAL_LIMIT;
  return {
    record(repo) {
      if (snapshots.length >= bound) snapshots.shift();
      snapshots.push(repo.snapshot());
    },
    discardLast() {
      snapshots.pop();
    },
    depth() {
      return snapshots.length;
    },
    undo(repo, steps) {
      if (!Number.isSafeInteger(steps) || steps < 1 || snapshots.length < steps) {
        return false;
      }
      let state = null;
      for (let count = 0; count < steps; count += 1) {
        state = snapshots.pop();
      }
      repo.restore(state);
      return true;
    },
  };
}

module.exports = { JOURNAL_LIMIT, createJournal };
