"use strict";
// Mutation journal with cloned before-images and reverse replay.
const domain = require("./domain");

function createJournal() {
  const transactions = [];

  function record(snapshots) {
    const frozen = snapshots.map((entry) => ({
      fid: entry.fid,
      before: entry.before === null ? null : domain.cloneRecord(entry.before)
    }));
    transactions.push(frozen);
  }

  function count() {
    return transactions.length;
  }

  function rollback(steps, registry) {
    if (steps <= 0 || transactions.length === 0) {
      return 0;
    }
    const actual = Math.min(steps, transactions.length);
    for (let turn = 0; turn < actual; turn += 1) {
      const snapshots = transactions.pop();
      for (let index = snapshots.length - 1; index >= 0; index -= 1) {
        const entry = snapshots[index];
        if (entry.before === null) {
          registry.delete(entry.fid);
        } else {
          registry.restore(entry.before);
        }
      }
    }
    return actual;
  }

  return { record, count, rollback };
}

module.exports = { createJournal };
