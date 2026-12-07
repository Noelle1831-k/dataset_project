"use strict";

// Snapshot journal implementing deterministic multi-step rollback.
function createJournal() {
  const snapshots = [];

  function capture(registry) {
    snapshots.push(registry.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    const available = depth();
    if (steps < 1 || steps > available) {
      return { ok: false, code: "RANGE", available };
    }
    for (let index = 0; index < steps; index += 1) {
      registry.restore(snapshots.pop());
    }
    return { ok: true, applied: steps, remaining: depth() };
  }

  return { capture, depth, rollback };
}

module.exports = { createJournal };
