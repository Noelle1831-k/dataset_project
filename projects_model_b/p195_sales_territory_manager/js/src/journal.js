"use strict";

// Bounded LIFO journal: snapshots are copied before mutation.
const MAX_JOURNAL = 8192;

function createJournal() {
  const entries = [];

  function record(kind, territoryId, before) {
    if (entries.length >= MAX_JOURNAL) {
      return false;
    }
    entries.push({ kind, territoryId, before });
    return true;
  }

  function available() {
    return entries.length;
  }

  function popSteps(steps) {
    const taken = [];
    for (let index = 0; index < steps; index += 1) {
      if (entries.length === 0) {
        break;
      }
      taken.push(entries.pop());
    }
    return taken;
  }

  return { record, available, popSteps };
}

module.exports = { createJournal, MAX_JOURNAL };
