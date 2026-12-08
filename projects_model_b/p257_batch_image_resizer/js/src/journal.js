"use strict";

function createJournal(limit = 512) {
  const snapshots = [];
  const labels = [];

  function record(label, repository) {
    if (snapshots.length >= limit) {
      snapshots.shift();
      labels.shift();
    }
    snapshots.push(repository.snapshot());
    labels.push(label);
  }

  function size() {
    return snapshots.length;
  }

  function rewind(repository, steps) {
    if (steps < 0 || steps > snapshots.length) {
      return false;
    }
    let target = null;
    for (let i = 0; i < steps; i += 1) {
      target = snapshots.pop();
      labels.pop();
    }
    if (steps > 0) {
      repository.restore(target);
    }
    return true;
  }

  return { record, size, rewind };
}

module.exports = { createJournal };
