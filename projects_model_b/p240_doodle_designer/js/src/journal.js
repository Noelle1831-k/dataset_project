"use strict";

const { cloneLayer } = require("./domain");

function createJournal() {
  const entries = [];

  function record(action, layerId, before) {
    entries.push({
      action,
      layerId,
      before: before ? cloneLayer(before) : null,
    });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (entries.length === 0) return null;
    const actual = Math.min(steps, entries.length);
    let replayed = 0;
    while (replayed < actual) {
      const entry = entries.pop();
      if (entry.action === "CREATE" || entry.before === null) {
        registry.remove(entry.layerId);
      } else {
        registry.restore(entry.before);
      }
      replayed += 1;
    }
    return replayed;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
