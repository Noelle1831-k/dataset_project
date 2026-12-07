"use strict";

function createJournal() {
  const entries = [];
  let seq = 0;

  function record(roll) {
    seq += 1;
    const entry = { seq, rollId: roll.id, sum: roll.sum };
    entries.push(entry);
    return entry;
  }

  function depth() {
    return entries.length;
  }

  function snapshot() {
    return entries.map((entry) => entry.rollId);
  }

  function rollback(amount, registry) {
    const removed = [];
    for (let i = 0; i < amount; i += 1) {
      const entry = entries.pop();
      registry.remove(entry.rollId);
      removed.push(entry);
    }
    return removed;
  }

  function lastId() {
    if (entries.length === 0) {
      return 0;
    }
    return entries[entries.length - 1].rollId;
  }

  function contains(rollId) {
    for (const entry of entries) {
      if (entry.rollId === rollId) {
        return true;
      }
    }
    return false;
  }

  return { record, depth, snapshot, rollback, lastId, contains };
}

module.exports = { createJournal };
