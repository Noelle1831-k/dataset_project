"use strict";

const { ProtocolError, parseToken, parseIntStrict } = require("./lexer");
const { createTrip, applyChanges } = require("./domain");

function createOperations(registry, journal) {
  return {
    registry,
    register(pairs) {
      const trip = createTrip(pairs);
      if (registry.contains(trip.id)) {
        throw new ProtocolError("ERR DUP_ID");
      }
      journal.record(registry.snapshot());
      registry.add(trip);
      return trip.id;
    },
    update(pairs) {
      const id = parseToken(pairs.id);
      const current = registry.get(id);
      const changed = applyChanges(current, pairs);
      journal.record(registry.snapshot());
      registry.replace(changed);
      return id;
    },
    remove(pairs) {
      const id = parseToken(pairs.id);
      registry.get(id);
      journal.record(registry.snapshot());
      registry.remove(id);
      return id;
    },
    rollback(pairs) {
      const steps = parseIntStrict(pairs.steps, 1, 500);
      const state = journal.rollback(steps);
      registry.restore(state);
      return steps;
    },
  };
}

module.exports = { createOperations };
