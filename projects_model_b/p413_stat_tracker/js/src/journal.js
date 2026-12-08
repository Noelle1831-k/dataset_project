"use strict";

function createJournal() {
  const entries = [];

  function record(command, registry) {
    const seq = entries.length + 1;
    entries.push({ seq, command, snapshot: registry.snapshot() });
    return seq;
  }

  function size() {
    return entries.length;
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    const target = entries[entries.length - steps];
    registry.restore(target.snapshot);
    entries.splice(entries.length - steps, steps);
    return { seq: target.seq, count: registry.count() };
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
