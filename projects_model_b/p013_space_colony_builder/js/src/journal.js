"use strict";
// Bounded rollback journal holding pre-mutation colony snapshots.

const { cloneColony } = require("./domain");
const SNAPSHOT_LIMIT = 40;

function createJournal(limit = SNAPSHOT_LIMIT) {
  const snapshots = [];

  function depth() {
    return snapshots.length;
  }

  function record(colony) {
    snapshots.push({ id: colony.id, colony: cloneColony(colony) });
    if (snapshots.length > limit) {
      snapshots.shift();
    }
  }

  function undo(repo, id) {
    for (let index = snapshots.length - 1; index >= 0; index -= 1) {
      const entry = snapshots[index];
      if (entry.id === id) {
        const restored = cloneColony(entry.colony);
        snapshots.splice(index, 1);
        repo.replace(restored);
        return restored;
      }
    }
    return null;
  }

  return { depth, record, undo };
}

module.exports = { createJournal };
