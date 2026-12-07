"use strict";
// Append-only mutation journal with snapshot-based rollback replay.

const { copyEntry } = require("./domain");

function cloneSnapshot(source) {
  const copy = new Map();
  for (const [key, entry] of source) copy.set(key, copyEntry(entry));
  return copy;
}

function createJournal() {
  const records = [];

  function record(snapshot, operation, entryId) {
    records.push({
      operation,
      entryId,
      snapshot: cloneSnapshot(snapshot),
    });
  }

  function depth() {
    return records.length;
  }

  function target(steps) {
    if (steps < 1 || steps > records.length) return null;
    const index = records.length - steps;
    const snapshot = records[index].snapshot;
    records.length = index;
    return cloneSnapshot(snapshot);
  }

  function labels() {
    return records.map((item) => item.operation + ":" + item.entryId);
  }

  return { record, depth, target, labels };
}

module.exports = { createJournal, cloneSnapshot };
