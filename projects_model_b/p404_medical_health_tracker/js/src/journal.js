"use strict";

function createJournal(registry, limit) {
  const maximum = limit === undefined ? 64 : limit;
  let snapshots = [registry.cloneUsers()];

  function depth() {
    return snapshots.length - 1;
  }

  function capture() {
    snapshots.push(registry.cloneUsers());
    if (snapshots.length > maximum + 1) {
      snapshots.splice(0, 1);
    }
  }

  function rollback(steps) {
    const available = snapshots.length - 1;
    if (steps < 1 || steps > available) {
      return false;
    }
    const target = snapshots.length - 1 - steps;
    registry.replaceUsers(snapshots[target]);
    snapshots = snapshots.slice(0, target + 1);
    return true;
  }

  function reset() {
    snapshots = [registry.cloneUsers()];
  }

  return { depth, capture, rollback, reset };
}

module.exports = { createJournal };
