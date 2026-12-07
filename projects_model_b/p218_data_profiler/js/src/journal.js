"use strict";

const { CommandError } = require("./lexer");

function createJournal(limit = 2500) {
  let entries = [];

  function record(label, registry) {
    if (entries.length >= limit) entries.shift();
    entries.push({ label, state: registry.snapshot() });
  }

  function undo(steps, registry) {
    if (steps < 1 || steps > entries.length) throw new CommandError("NO_HISTORY");
    const target = entries[entries.length - steps];
    registry.restore(target.state);
    entries = entries.slice(0, entries.length - steps);
    return steps;
  }

  function depth() {
    return entries.length;
  }

  function latestLabel() {
    if (entries.length === 0) return "NONE";
    return entries[entries.length - 1].label;
  }

  return { record, undo, depth, latestLabel };
}

module.exports = { createJournal };
