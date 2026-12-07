"use strict";

function createJournal() {
  const entries = [];

  function record(snapshotValue) {
    entries.push(snapshotValue);
  }

  function depth() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function rollback(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    let snapshotValue = null;
    for (let i = 0; i < steps; i += 1) {
      snapshotValue = entries.pop();
    }
    return snapshotValue;
  }

  return { record, depth, isEmpty, rollback };
}

module.exports = { createJournal };
