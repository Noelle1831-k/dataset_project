"use strict";

const { ProtocolError } = require("./lexer");

const MAX_SNAPSHOTS = 100;

function createJournal() {
  const snapshots = [];

  function capture(registry) {
    snapshots.push(registry.snapshot());
    if (snapshots.length > MAX_SNAPSHOTS) snapshots.shift();
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (snapshots.length === 0) throw new ProtocolError("EMPTY");
    if (steps > snapshots.length) throw new ProtocolError("HISTORY");
    const index = snapshots.length - steps;
    const saved = snapshots[index];
    snapshots.splice(index, steps);
    registry.restore(saved);
    return steps;
  }

  return { capture, depth, rollback };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
