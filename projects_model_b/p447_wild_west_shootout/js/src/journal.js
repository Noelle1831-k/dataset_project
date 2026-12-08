"use strict";

const { DomainError } = require("./domain");

function createJournal(registry, capacity = 1200) {
  const entries = [];

  function record(action, snapshot) {
    if (entries.length >= capacity) entries.shift();
    entries.push({ action, snapshot });
  }

  function size() {
    return entries.length;
  }

  function rollback(steps, target = registry) {
    if (steps < 1 || steps > entries.length) throw new DomainError("HISTORY");
    const image = entries[entries.length - steps].snapshot;
    target.restore(image);
    entries.splice(entries.length - steps, steps);
    return entries.length;
  }

  function actions(limit = 8) {
    return entries.slice(Math.max(0, entries.length - limit))
      .map((entry) => entry.action);
  }

  function clear() {
    entries.splice(0, entries.length);
  }

  return { record, size, rollback, actions, clear };
}

module.exports = { createJournal };
