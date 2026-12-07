"use strict";

const domain = require("./domain");

// Transaction log of inverse operations for deterministic rollback.
function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(kind, layerId, prev) {
    entries.push({ kind, id: layerId, prev });
  }

  function invert(registry, entry) {
    if (entry.kind === "CREATE") {
      registry.drop(entry.id);
      return;
    }
    const layer = registry.find(entry.id);
    if (!layer) {
      return;
    }
    if (entry.kind === "REMOVE") {
      layer.status = domain.STATUS_LIVE;
    } else {
      domain.restore(layer, entry.prev);
    }
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    let undone = 0;
    while (undone < steps) {
      const entry = entries.pop();
      invert(registry, entry);
      undone += 1;
    }
    return undone;
  }

  return { depth, record, rollback };
}

module.exports = { createJournal };
