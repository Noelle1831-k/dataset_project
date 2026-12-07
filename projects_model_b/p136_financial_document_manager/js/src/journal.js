"use strict";

function createJournal(limit = 1000) {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(registry) {
    if (snapshots.length >= limit) {
      snapshots.shift();
    }
    snapshots.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    let applied = 0;
    let target = undefined;
    while (applied < steps && snapshots.length > 0) {
      target = snapshots.pop();
      applied += 1;
    }
    if (target !== undefined) {
      registry.restore(target);
    }
    return applied;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { depth, record, rollback, clear };
}

module.exports = { createJournal };
