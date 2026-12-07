"use strict";

const { ArgError } = require("./lexer");

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function capture(label, registry) {
    entries.push({ label, state: registry.snapshot() });
    return entries.length;
  }

  function describe(index) {
    if (index < 0 || index >= entries.length) {
      return "";
    }
    return `${entries[index].label}@${entries[index].state.tick}`;
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > entries.length) {
      throw new ArgError("JOURNAL");
    }
    const entry = entries[entries.length - steps];
    registry.restore(entry.state);
    entries.splice(entries.length - steps, steps);
    return steps;
  }

  function labels() {
    return entries.map((entry) => entry.label);
  }

  function lastLabel() {
    return entries.length === 0 ? undefined : entries[entries.length - 1].label;
  }

  return { depth, capture, describe, rollback, labels, lastLabel };
}

module.exports = { createJournal };
