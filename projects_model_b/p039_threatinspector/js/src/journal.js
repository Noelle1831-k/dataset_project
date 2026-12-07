"use strict";

const { cloneRecord, invalid } = require("./domain");

function createJournal() {
  const snapshots = [];
  let mutations = 0;
  let rollbacks = 0;
  let restored = 0;

  function capture(records) {
    snapshots.push(records.map(cloneRecord));
    mutations += 1;
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > snapshots.length) throw invalid("RANGE");
    const target = snapshots[snapshots.length - steps];
    registry.restore(target);
    snapshots.length = snapshots.length - steps;
    rollbacks += 1;
    restored += steps;
    return steps;
  }

  return {
    capture, depth, rollback,
    stats: () => ({ mutations, rollbacks, restored }),
  };
}

module.exports = { createJournal };
