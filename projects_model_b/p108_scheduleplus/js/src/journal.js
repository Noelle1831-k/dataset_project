"use strict";

function createJournal() {
  const entries = [{ seq: 0, kind: "INIT", snapshot: new Map() }];
  let sequence = 0;

  function record(kind, registry) {
    sequence += 1;
    entries.push({ seq: sequence, kind, snapshot: registry.exportState() });
    return sequence;
  }

  function depth() {
    return entries.length - 1;
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > depth()) {
      return 0;
    }
    const index = entries.length - 1 - steps;
    registry.loadState(entries[index].snapshot);
    entries.length = index + 1;
    sequence = entries[index].seq;
    return registry.count();
  }

  function lastKind() {
    return entries.length === 0 ? "INIT" : entries[entries.length - 1].kind;
  }

  function replayKinds() {
    return entries.map((entry) => entry.kind);
  }

  return { record, depth, rollback, lastKind, replayKinds };
}

module.exports = { createJournal };
