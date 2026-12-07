"use strict";

const { InputError } = require("./lexer");

function createJournal() {
  const snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, count) {
    if (count < 1 || count > snapshots.length) {
      throw new InputError("RANGE");
    }
    const target = snapshots[snapshots.length - count];
    registry.restore(target);
    snapshots.splice(snapshots.length - count, count);
    return registry;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
