/* Snapshot history used by deterministic rollback replay. */
function createJournal(limit = 1000) {
  const snapshots = [];

  function clone(value) {
    return JSON.parse(JSON.stringify(value));
  }

  function depth() {
    return snapshots.length;
  }

  function capture(state) {
    snapshots.push(clone(state));
    if (snapshots.length > limit) snapshots.shift();
  }

  function canRestore(steps) {
    return Number.isInteger(steps) && steps > 0 && steps <= snapshots.length;
  }

  function restore(steps) {
    let restored = null;
    for (let i = 0; i < steps; i += 1) restored = snapshots.pop();
    return restored;
  }

  function clear() {
    snapshots.length = 0;
  }

  return { depth, capture, canRestore, restore, clear };
}

module.exports = { createJournal };
