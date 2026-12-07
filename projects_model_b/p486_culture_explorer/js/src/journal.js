"use strict";

function createJournal() {
  const snapshots = [];
  function record(registry) {
    snapshots.push(registry.snapshot());
  }
  function undo(registry, count) {
    if (count < 1 || count > snapshots.length) {
      return false;
    }
    for (let step = 0; step < count; step += 1) {
      const image = snapshots.pop();
      registry.restore(image);
    }
    return true;
  }
  function depth() {
    return snapshots.length;
  }
  function clear() {
    snapshots.length = 0;
  }
  return { record, undo, depth, clear };
}

module.exports = { createJournal };
