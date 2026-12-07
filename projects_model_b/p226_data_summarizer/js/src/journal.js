"use strict";
const { ProtocolError } = require("./lexer");
const MAX_HISTORY = 600;

function createJournal() {
  const snapshots = [];

  function capture(registry) {
    if (snapshots.length >= MAX_HISTORY) throw new ProtocolError("CAPACITY");
    snapshots.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    let restored = 0;
    while (restored < steps && snapshots.length > 0) {
      registry.restore(snapshots.pop());
      restored += 1;
    }
    return restored;
  }

  function depth() {
    return snapshots.length;
  }

  return { capture, rollback, depth };
}

module.exports = { MAX_HISTORY, createJournal };
