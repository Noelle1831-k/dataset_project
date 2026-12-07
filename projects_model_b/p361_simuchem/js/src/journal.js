"use strict";

// Undo journal with full-state snapshots and generation tracking.

function createJournal() {
  const entries = [];
  let revision = 0;

  function record(registry) {
    entries.push({ revision, state: registry.clone() });
    revision += 1;
  }

  function depth() {
    return entries.length;
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= entries.length;
  }

  function rollback(steps) {
    if (!canRollback(steps)) {
      return { state: null, popped: 0 };
    }
    let state = null;
    for (let i = 0; i < steps; i += 1) {
      const entry = entries.pop();
      state = entry.state;
      revision = entry.revision;
    }
    return { state, popped: steps };
  }

  function lastAction() {
    if (entries.length === 0) {
      return -1;
    }
    return entries[entries.length - 1].revision;
  }

  function currentRevision() {
    return revision;
  }

  return { record, depth, canRollback, rollback, lastAction, currentRevision };
}

module.exports = { createJournal };
