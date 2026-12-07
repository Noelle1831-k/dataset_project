"use strict";
// Reversible mutation log backed by immutable before-images.

const { CliError } = require("./lexer");

function createJournal() {
  const entries = [];

  function record(action, rid, before) {
    entries.push({ action, rid, before });
  }

  function depth() {
    return entries.length;
  }

  function rollback(steps, registry) {
    if (steps < 0 || steps > entries.length) {
      throw new CliError("RANGE");
    }
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      if (entry.before === undefined || entry.before === null) {
        registry.remove(entry.rid);
      } else {
        registry.put(entry.before);
      }
    }
    return steps;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
