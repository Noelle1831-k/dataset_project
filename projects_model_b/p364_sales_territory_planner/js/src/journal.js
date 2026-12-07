"use strict";

const HISTORY_CAP = 200;

function createJournal() {
  let entries = [];

  function record(registry, action, target) {
    entries.push({
      action,
      target,
      snapshot: registry.snapshot(),
    });
    if (entries.length > HISTORY_CAP) entries.shift();
  }

  function undo(registry, steps) {
    if (entries.length === 0 || steps > entries.length) return false;
    const index = entries.length - steps;
    registry.restore(entries[index].snapshot);
    entries.splice(index, steps);
    return true;
  }

  return {
    record,
    undo,
    depth: () => entries.length,
    latest: () => (entries.length === 0 ? undefined : entries[entries.length - 1]),
  };
}

module.exports = { HISTORY_CAP, createJournal };
