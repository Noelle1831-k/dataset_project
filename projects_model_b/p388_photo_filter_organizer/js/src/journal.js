"use strict";

const { cloneFilter } = require("./domain");

function createJournal(limit) {
  // Ordered stack of pre-image snapshots used for backwards replay.
  const cap = limit === undefined ? -1 : limit;
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(fid, previous) {
    // Append a defensive copy before the mutation touches live state.
    entries.push({ fid, prev: cloneFilter(previous) });
    while (cap >= 0 && entries.length > cap) {
      entries.shift();
    }
  }

  function replay(registry, steps) {
    // Undo up to `steps` snapshots, returning how many were actually applied.
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.fid, cloneFilter(entry.prev));
      applied += 1;
    }
    return applied;
  }

  function clear() {
    entries.length = 0;
  }

  function peek() {
    return entries.length === 0 ? null : entries[entries.length - 1];
  }

  return { depth, record, replay, clear, peek };
}

function truncate(journal, limit) {
  // Report whether the journal currently exceeds its configured capacity.
  if (limit < 0) {
    return 0;
  }
  return journal.depth() > limit ? journal.depth() - limit : 0;
}

module.exports = { createJournal, truncate };
