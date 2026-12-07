"use strict";

const { decodeInt, decodeWord } = require("./lexer");
const { buildTrip, applyChanges } = require("./domain");

function makeResult(code, lines) {
  return { ok: code === "", code, lines: lines || [] };
}

function createOperationEngine(registry, journal) {
  function add(fields) {
    const built = buildTrip(fields);
    if (built.error) return makeResult(built.error);
    const error = registry.add(built.trip);
    if (error) return makeResult(error);
    journal.recordAdd(built.trip);
    return makeResult("", ["OK ADD id=" + built.trip.id]);
  }

  function update(fields) {
    if (fields.id === undefined) return makeResult("MISSING_ARG");
    const ident = decodeWord(fields.id, 24);
    if (ident.error) return makeResult(ident.error);
    const current = registry.get(ident.value);
    if (current === null) return makeResult("NOT_FOUND");
    const changes = {};
    for (const key of Object.keys(fields)) {
      if (key !== "id") changes[key] = fields[key];
    }
    const changed = applyChanges(current, changes);
    if (changed.error) return makeResult(changed.error);
    journal.recordUpdate(current);
    registry.replace(changed.trip);
    return makeResult("", ["OK UPDATE id=" + ident.value + " changed=" + Object.keys(changes).length]);
  }

  function remove(fields) {
    const keys = Object.keys(fields);
    if (keys.length !== 1 || keys[0] !== "id") {
      return makeResult(keys.includes("id") ? "BAD_ARG" : "MISSING_ARG");
    }
    const ident = decodeWord(fields.id, 24);
    if (ident.error) return makeResult(ident.error);
    const current = registry.get(ident.value);
    if (current === null) return makeResult("NOT_FOUND");
    journal.recordRemove(current);
    registry.remove(ident.value);
    return makeResult("", ["OK REMOVE id=" + ident.value]);
  }

  function rollback(fields) {
    if (Object.keys(fields).some((key) => key !== "steps")) return makeResult("BAD_ARG");
    const raw = fields.steps === undefined ? "1" : fields.steps;
    const steps = decodeInt(raw, 1, 500);
    if (steps.error) return makeResult(fields.steps === undefined ? "MISSING_ARG" : steps.error);
    if (steps.value > journal.depth()) return makeResult("EMPTY");
    journal.rollback(registry, steps.value);
    return makeResult("", ["OK ROLLBACK steps=" + steps.value]);
  }

  return { registry, journal, add, update, remove, rollback };
}

module.exports = { createOperationEngine };
