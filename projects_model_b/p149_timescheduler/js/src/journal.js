"use strict";

function createJournal() {
  const snapshots = [];
  return {
    remember(repository) {
      snapshots.push(repository.snapshot());
    },
    available() {
      return snapshots.length;
    },
    rollback(repository, count) {
      const target = snapshots[snapshots.length - count];
      snapshots.splice(snapshots.length - count, count);
      repository.restore(target);
    },
    clear() {
      snapshots.splice(0, snapshots.length);
    },
  };
}

module.exports = { createJournal };
