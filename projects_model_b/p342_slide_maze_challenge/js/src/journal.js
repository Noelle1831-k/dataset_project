"use strict";

const { stateSnapshot, restoreSnapshot } = require("./domain");

function createJournal(capacity) {
  // Bounded stack of pre-operation snapshots used for replay.
  const limit = capacity || 64;
  let entries = [];

  function reset() {
    entries = [];
  }

  function record(label, run) {
    entries.push({ label, snapshot: stateSnapshot(run) });
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function size() {
    return entries.length;
  }

  function undo(run, requested) {
    // Pop newest snapshots and restore the oldest one reached.
    const actual = Math.min(requested, entries.length);
    let target = null;
    const labels = [];
    for (let i = 0; i < actual; i += 1) {
      const entry = entries.pop();
      target = entry.snapshot;
      labels.push(entry.label);
    }
    if (target !== null) {
      restoreSnapshot(run, target);
    }
    return { actual, labels };
  }

  function lastLabel() {
    return entries.length ? entries[entries.length - 1].label : null;
  }

  return { reset, record, size, undo, lastLabel };
}

module.exports = { createJournal };
