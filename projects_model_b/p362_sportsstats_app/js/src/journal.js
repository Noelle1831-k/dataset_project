"use strict";

const lex = require("./lexer");

function createJournal() {
  const snapshots = [];

  function history() {
    return snapshots.length;
  }

  function capture(registry) {
    snapshots.push(registry.snapshot());
  }

  function rewind(registry, steps) {
    if (steps < 0 || steps > snapshots.length) {
      throw new lex.ProtocolError("ROLLBACK", "steps=" + steps);
    }
    const target = snapshots.length - steps;
    if (steps > 0) {
      registry.restore(snapshots[target]);
    }
    snapshots.splice(target);
    return snapshots.length;
  }

  return { history, capture, rewind };
}

function parseRollback(fields) {
  lex.requireFields(fields, ["steps"]);
  lex.rejectUnknown(fields, ["steps"]);
  return lex.parseIntStrict(fields.steps, 0, 1000, "steps");
}

module.exports = { createJournal, parseRollback };
