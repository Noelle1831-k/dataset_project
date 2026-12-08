// Snapshot stack and reverse-order transactional replay.
function createJournal() {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    let applied = 0;
    let remaining = steps;
    while (remaining > 0 && snapshots.length > 0) {
      const state = snapshots.pop();
      registry.restore(state);
      applied += 1;
      remaining -= 1;
    }
    return applied;
  }

  function clear() {
    snapshots.length = 0;
  }

  function latestCount() {
    if (snapshots.length === 0) {
      return -1;
    }
    return snapshots[snapshots.length - 1].size;
  }

  return { depth, record, rollback, clear, latestCount };
}

module.exports = { createJournal };
