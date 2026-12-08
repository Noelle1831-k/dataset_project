"use strict";

function createJournal(registry) {
  const entries = [registry.snapshot()];
  let replays = 0;

  function depth() {
    return entries.length - 1;
  }

  function record() {
    entries.push(registry.snapshot());
    return entries.length - 1;
  }

  function rollback(steps) {
    if (steps < 1) return "ARG";
    if (steps > depth()) return "NO_HISTORY";
    for (let index = 0; index < steps; index += 1) entries.pop();
    replays += 1;
    registry.restore(entries[entries.length - 1]);
    return null;
  }

  function describe(steps) {
    return `OK ROLLBACK steps=${steps} depth=${depth()} frames=${registry.frameCount()} ` +
      `projects=${registry.projectCount()}`;
  }

  return {
    depth,
    record,
    rollback,
    describe,
    replays: () => replays,
    entryCount: () => entries.length,
  };
}

module.exports = { createJournal };
