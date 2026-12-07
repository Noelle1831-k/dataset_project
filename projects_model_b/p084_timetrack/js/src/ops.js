"use strict";

const { MAX_ACTIVE, MAX_ROLLBACK, buildActivity } = require("./domain");

function createOperationEngine(registry, journal) {
  function add(ident, category, minutes) {
    if (registry.find(ident) !== undefined) {
      return ["ERR EXISTS"];
    }
    if (registry.activeCount() >= MAX_ACTIVE) {
      return ["ERR LIMIT"];
    }
    journal.record(registry.snapshot());
    registry.insert(buildActivity(ident, category, minutes));
    return [`OK ADD ${ident} ${category} ${minutes}`];
  }

  function update(ident, minutes) {
    const current = registry.find(ident);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.snapshot());
    const updated = registry.replaceMinutes(ident, minutes);
    return [`OK UPDATE ${ident} ${current.minutes} ${updated.minutes}`];
  }

  function remove(ident) {
    const current = registry.find(ident);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.snapshot());
    registry.remove(ident);
    return [`OK REMOVE ${ident} ${current.minutes}`];
  }

  function rollback(steps) {
    if (steps > MAX_ROLLBACK) {
      return ["ERR RANGE"];
    }
    const applied = journal.rollback(steps, registry);
    return [`OK ROLLBACK ${applied} ${journal.depth()}`];
  }

  return { add, update, remove, rollback };
}

module.exports = { createOperationEngine };
