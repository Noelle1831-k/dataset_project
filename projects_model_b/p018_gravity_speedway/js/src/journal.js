/* Bounded before-state history for deterministic replay. */

function createJournal(maxSnapshots = 64) {
  let snapshots = [];

  function record(snapshot) {
    if (snapshots.length >= maxSnapshots) {
      snapshots.shift();
    }
    snapshots.push(snapshot);
  }

  function rollback(count) {
    if (!Number.isInteger(count) || count < 1 || count > snapshots.length) {
      return undefined;
    }
    const targetIndex = snapshots.length - count;
    const target = snapshots[targetIndex];
    snapshots = snapshots.slice(0, targetIndex);
    return target;
  }

  function depth() {
    return snapshots.length;
  }

  return { record, rollback, depth };
}

module.exports = { createJournal };
