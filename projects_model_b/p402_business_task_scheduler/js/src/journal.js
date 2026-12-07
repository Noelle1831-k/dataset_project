"use strict";

function createJournal() {
  const entries = [];

  function record(action, registry) {
    entries.push({ sequence: entries.length + 1, action, state: registry.snapshot() });
  }

  function depth() {
    return entries.length;
  }

  function undo(steps, registry) {
    const total = entries.length;
    if (steps <= 0 || steps > total) {
      return { ok: false, undone: 0, revision: total };
    }
    const target = total - steps;
    const saved = entries[target];
    registry.restore(saved.state);
    entries.splice(target, total - target);
    return { ok: true, undone: steps, revision: entries.length };
  }

  function lastAction() {
    if (entries.length === 0) {
      return "";
    }
    return entries[entries.length - 1].action;
  }

  return { entries, record, depth, undo, lastAction };
}

module.exports = { createJournal };
