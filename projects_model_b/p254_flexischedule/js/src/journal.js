"use strict";

function createJournal(registry) {
  const entries = [];
  function canRollback(steps) {
    return Number.isInteger(steps) && steps >= 1 && steps <= entries.length;
  }
  function restorePoint(steps) {
    return entries[entries.length - steps];
  }
  return {
    record(snapshot) { entries.push(snapshot); },
    depth() { return entries.length; },
    canRollback,
    rollback(steps) {
      if (!canRollback(steps)) return { ok: false, lines: ["ERR E_RANGE"] };
      const target = restorePoint(steps);
      registry.restore(target);
      entries.splice(entries.length - steps, steps);
      return { ok: true, lines: [`OK ROLLBACK steps=${steps} remaining=${registry.size()}`] };
    },
  };
}

module.exports = { createJournal };
