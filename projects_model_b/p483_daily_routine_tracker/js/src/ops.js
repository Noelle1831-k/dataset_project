"use strict";

const { createRoutine } = require("./domain");

function createOperationEngine(registry, journal) {
  function register(id, name, target, priority, daysMask) {
    if (registry.contains(id)) return { ok: false, code: "DUPLICATE_ID" };
    const routine = createRoutine(id, name, target, priority, daysMask);
    journal.record(registry);
    registry.add(routine);
    return { ok: true, id, version: registry.bumpVersion() };
  }

  function log(id, slot, minutes) {
    const routine = registry.find(id);
    if (routine === null) return { ok: false, code: "NOT_FOUND" };
    journal.record(registry);
    routine.logs[slot] = minutes;
    return { ok: true, id, version: registry.bumpVersion() };
  }

  function update(id, options) {
    const routine = registry.find(id);
    if (routine === null) return { ok: false, code: "NOT_FOUND" };
    const fields = Object.keys(options);
    if (fields.length === 0) return { ok: false, code: "MISSING_ARG" };
    journal.record(registry);
    if (options.target !== undefined) routine.target = options.target;
    if (options.priority !== undefined) routine.priority = options.priority;
    if (options.daysMask !== undefined) routine.daysMask = options.daysMask;
    return { ok: true, id, version: registry.bumpVersion() };
  }

  function remove(id) {
    if (!registry.contains(id)) return { ok: false, code: "NOT_FOUND" };
    journal.record(registry);
    registry.remove(id);
    return { ok: true, id, version: registry.bumpVersion() };
  }

  function rollback() {
    const version = journal.rollback(registry);
    if (version === null) return { ok: false, code: "EMPTY_JOURNAL" };
    return { ok: true, version };
  }

  return { register, log, update, remove, rollback };
}

module.exports = { createOperationEngine };
