"use strict";

const { allowOnly, parseUint, protocolError, requireField } = require("./lexer");

function createJournal() {
  const entries = [];

  function record(repository, operation) {
    entries.push({ operation, snapshot: repository.copyState() });
  }

  function size() {
    return entries.length;
  }

  function rollback(repository, steps) {
    if (entries.length === 0) {
      throw protocolError("EMPTY");
    }
    if (steps > entries.length) {
      throw protocolError("RANGE");
    }
    const entry = entries[entries.length - steps];
    repository.restore(entry.snapshot);
    entries.splice(entries.length - steps, steps);
    return steps;
  }

  function handle(fields, repository) {
    allowOnly(fields, ["steps"]);
    const steps = parseUint(requireField(fields, "steps"));
    if (steps < 1) {
      throw protocolError("ARG");
    }
    const reverted = rollback(repository, steps);
    return `OK ROLLBACK steps=${steps} reverted=${reverted} players=${repository.count()}`;
  }

  return { record, size, rollback, handle };
}

module.exports = { createJournal };
