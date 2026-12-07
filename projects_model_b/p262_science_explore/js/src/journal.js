"use strict";

// Bounded snapshot journal supporting deterministic rollback replay.

const MAX_DEPTH = 256;

function createJournal(limit) {
  const entries = [];
  const depthLimit = limit || MAX_DEPTH;
  let sequence = 0;

  function record(action, sid, snapshot) {
    sequence += 1;
    entries.push({ seq: sequence, action, sid, snapshot });
    while (entries.length > depthLimit) {
      entries.shift();
    }
    return sequence;
  }

  function depth() {
    return entries.length;
  }

  function lastAction() {
    if (entries.length === 0) {
      return "none";
    }
    return entries[entries.length - 1].action;
  }

  function peek(back) {
    const offset = back || 0;
    const index = entries.length - 1 - offset;
    if (index < 0 || index >= entries.length) {
      return undefined;
    }
    return entries[index];
  }

  function rollback(steps) {
    let applied = 0;
    let restored;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      restored = entry.snapshot;
      applied += 1;
    }
    return { applied, restored };
  }

  function clear() {
    entries.length = 0;
    sequence = 0;
  }

  return { record, depth, lastAction, peek, rollback, clear };
}

module.exports = { createJournal, MAX_DEPTH };
