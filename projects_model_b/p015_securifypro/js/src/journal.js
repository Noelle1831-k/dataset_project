"use strict";

function createJournal() {
  const entries = [];

  function record(operation, assetId, before) {
    entries.push({ operation, assetId, before });
  }

  function pop() {
    return entries.pop();
  }

  function size() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function lastOperation() {
    return entries.length === 0 ? undefined : entries[entries.length - 1].operation;
  }

  function operationCounts() {
    const counts = {};
    for (const entry of entries) {
      counts[entry.operation] = (counts[entry.operation] || 0) + 1;
    }
    return counts;
  }

  return { record, pop, size, isEmpty, lastOperation, operationCounts };
}

module.exports = { createJournal };
