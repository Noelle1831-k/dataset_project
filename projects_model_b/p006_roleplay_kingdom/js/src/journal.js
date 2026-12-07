"use strict";

function createJournal(limit = 48) {
  const snapshots = [];

  function capture(registry, turns) {
    if (snapshots.length >= limit) snapshots.shift();
    snapshots.push({ state: registry.snapshot(), turns });
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > snapshots.length) {
      return { ok: false, code: "ROLLBACK_RANGE", turns: 0 };
    }
    let turns = 0;
    for (let i = 0; i < steps; i += 1) {
      const entry = snapshots.pop();
      registry.restore(entry.state);
      turns = entry.turns;
    }
    return { ok: true, code: "", turns };
  }

  return { capture, rollback, snapshots };
}

module.exports = { createJournal };
