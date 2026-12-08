"use strict";

const { domainError } = require("./domain");

function createJournal(limit = 2000) {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
    if (snapshots.length > limit) {
      snapshots.shift();
    }
  }

  function size() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (snapshots.length === 0) {
      throw domainError("EMPTY");
    }
    let restored = 0;
    while (restored < steps && snapshots.length > 0) {
      registry.restore(snapshots.pop());
      restored += 1;
    }
    return restored;
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
