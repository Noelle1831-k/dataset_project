"use strict";

function createJournal(registry) {
  let snapshots = [registry.snapshot()];

  function version() {
    return snapshots.length - 1;
  }

  function record() {
    snapshots.push(registry.snapshot());
    return version();
  }

  function restore(targetVersion, targetRegistry) {
    if (targetVersion < 0 || targetVersion >= snapshots.length) {
      return false;
    }
    targetRegistry.restore(snapshots[targetVersion]);
    snapshots = snapshots.slice(0, targetVersion + 1);
    return true;
  }

  function latest() {
    return snapshots[snapshots.length - 1];
  }

  return { version, record, restore, latest };
}

module.exports = { createJournal };
