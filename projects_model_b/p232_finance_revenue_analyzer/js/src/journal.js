"use strict";

function createJournal() {
  const snapshots = [];
  const labels = [];

  function remember(registry, label) {
    snapshots.push(registry.snapshot());
    labels.push(label);
  }

  function rollback(registry) {
    if (snapshots.length === 0) return null;
    const saved = snapshots.pop();
    labels.pop();
    registry.restore(saved);
    return snapshots.length;
  }

  function depth() {
    return snapshots.length;
  }

  return { remember, rollback, depth };
}

module.exports = { createJournal };
