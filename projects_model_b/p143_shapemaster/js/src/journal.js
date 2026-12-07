"use strict";
// Linear revision history and snapshot rewind support.
const { LexError } = require("./lexer");

function createJournal() {
  const snapshots = [[]];
  const labels = ["INIT"];

  function revision() {
    return snapshots.length - 1;
  }

  function record(registry, label) {
    snapshots.push(registry.snapshot());
    labels.push(label);
    return revision();
  }

  function rollback(registry, steps) {
    if (steps < 1) throw new LexError("RANGE");
    const target = revision() - steps;
    if (target < 0) throw new LexError("RANGE");
    registry.restore(snapshots[target]);
    snapshots.length = target + 1;
    labels.length = target + 1;
    return target;
  }

  function lastLabel() {
    return labels[labels.length - 1];
  }

  function depth() {
    return snapshots.length;
  }

  return { revision, record, rollback, lastLabel, depth };
}

module.exports = { createJournal };
