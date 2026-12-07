"use strict";

// Bounded LIFO snapshot journal used by rollback replay.
const { ProtocolError } = require("./lexer");

const MAX_HISTORY = 256;

function createJournal() {
  const snapshots = [];

  function record(registry) {
    if (snapshots.length >= MAX_HISTORY) {
      snapshots.shift();
    }
    snapshots.push(registry.clone());
  }

  function remaining() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (snapshots.length === 0) {
      throw new ProtocolError("EMPTY");
    }
    const actual = Math.min(steps, snapshots.length);
    let restored = registry;
    for (let index = 0; index < actual; index += 1) {
      restored = snapshots.pop();
    }
    return { registry: restored, actual };
  }

  function clear() {
    snapshots.length = 0;
  }

  return { clear, record, remaining, rollback };
}

module.exports = { MAX_HISTORY, createJournal };
