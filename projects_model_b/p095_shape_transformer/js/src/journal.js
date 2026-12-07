"use strict";

function createJournal() {
  let snapshots = [{}];
  let version = 0;

  return {
    commit(registry) {
      version += 1;
      snapshots = snapshots.slice(0, version);
      snapshots.push(registry.snapshot());
      return version;
    },
    currentVersion() {
      return version;
    },
    canRestore(target) {
      return target >= 0 && target <= version;
    },
    restore(registry, target) {
      if (!this.canRestore(target)) {
        return false;
      }
      registry.restore(snapshots[target]);
      version = target;
      snapshots = snapshots.slice(0, target + 1);
      return true;
    },
  };
}

module.exports = { createJournal };
