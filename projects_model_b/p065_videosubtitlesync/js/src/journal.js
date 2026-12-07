// Transaction journal retaining full pre-mutation registry snapshots.
function createJournal() {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= snapshots.length;
  }

  function rollback(registry, steps) {
    if (!canRollback(steps)) return null;
    for (let index = 0; index < steps; index += 1) {
      const saved = snapshots.pop();
      registry.restore(saved);
    }
    return registry.count();
  }

  return { depth, record, canRollback, rollback };
}

module.exports = { createJournal };
