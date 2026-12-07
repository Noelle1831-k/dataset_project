"use strict";

function createJournal() {
  const entries = [];

  function record(operation, ident, snapshot) {
    entries.push({ operation, ident, state: { ...snapshot } });
  }

  function depth() {
    return entries.length;
  }

  function describeLast() {
    if (entries.length === 0) {
      return "NONE";
    }
    const entry = entries[entries.length - 1];
    return `${entry.operation}:${entry.ident}`;
  }

  function revert(steps) {
    if (steps < 1) {
      return { state: null, error: "BAD_ARG" };
    }
    if (steps > entries.length) {
      return { state: null, error: "UNDERFLOW" };
    }
    const target = entries[entries.length - steps].state;
    entries.splice(entries.length - steps, steps);
    return { state: { ...target }, error: null };
  }

  return { record, depth, describeLast, revert };
}

module.exports = { createJournal };
