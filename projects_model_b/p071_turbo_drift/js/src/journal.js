"use strict";
class JournalError extends Error {
  constructor(code) { super(code); this.code = code; }
}
function createJournal(registry) {
  const snapshots = [];
  function capture() { snapshots.push(registry.snapshot()); }
  function depth() { return snapshots.length; }
  function rollback(steps) {
    if (steps < 1) throw new JournalError("BAD_ARG");
    if (steps > snapshots.length) throw new JournalError("EMPTY");
    const target = snapshots[snapshots.length - steps];
    registry.restore(target);
    snapshots.length -= steps;
    return steps;
  }
  function entries() {
    return snapshots.map((shot, index) => ({ index, cars: shot.size }));
  }
  return { capture, depth, rollback, entries };
}
module.exports = { JournalError, createJournal };
