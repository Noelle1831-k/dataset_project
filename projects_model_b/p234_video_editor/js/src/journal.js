"use strict";

const { MAX_HISTORY, DomainError } = require("./domain");
const { createRegistry, cloneRegistry } = require("./registry");

function createJournal() {
  const snapshots = [createRegistry()];

  function version() {
    return snapshots.length - 1;
  }

  function canRecord() {
    return snapshots.length < MAX_HISTORY;
  }

  function record(registry) {
    if (!canRecord()) {
      throw new DomainError("FULL");
    }
    snapshots.push(cloneRegistry(registry));
  }

  function restore(target) {
    if (target < 0 || target >= snapshots.length) {
      throw new DomainError("RANGE");
    }
    const restored = cloneRegistry(snapshots[target]);
    snapshots.length = target + 1;
    return restored;
  }

  return { version, canRecord, record, restore };
}

module.exports = { createJournal };
