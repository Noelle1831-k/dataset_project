"use strict";
// Bounded transaction journal of pre-mutation registry snapshots.

const { DomainError } = require("./domain");
const HISTORY_CAP = 256;

function createJournal() {
  const entries = [];
  let seq = 0;

  function push(registry) {
    seq += 1;
    entries.push(registry.snapshot());
    while (entries.length > HISTORY_CAP) entries.shift();
  }

  function depth() {
    return entries.length;
  }

  function restore(registry, steps) {
    if (entries.length === 0) throw new DomainError("EMPTY");
    const undone = Math.min(steps, entries.length);
    const target = entries[entries.length - undone];
    registry.load(target);
    entries.length = entries.length - undone;
    return undone;
  }

  function record(kind, rid) {
    return "seq=" + seq + " kind=" + kind + " id=" + rid;
  }

  return { push, depth, restore, record };
}

module.exports = { createJournal, HISTORY_CAP };
