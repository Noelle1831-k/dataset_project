"use strict";

function createJournal() {
  const snapshots = [];

  function capture(repository) {
    snapshots.push(repository.snapshot());
    if (snapshots.length > 4096) snapshots.shift();
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(steps, repository) {
    if (steps <= 0 || steps > snapshots.length) return null;
    const target = snapshots[snapshots.length - steps];
    snapshots.splice(snapshots.length - steps, steps);
    repository.restore(target);
    return snapshots.length;
  }

  function summary() {
    return "journal depth=" + snapshots.length;
  }

  return { capture, depth, rollback, summary };
}

module.exports = { createJournal };
