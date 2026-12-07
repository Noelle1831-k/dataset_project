"use strict";

const {
  canonicalId, parseInteger, splitPair, validTitle,
} = require("./lexer");
const {
  MAX_DURATION, MAX_PRIORITY, MIN_DURATION, MIN_PRIORITY,
  STATUS_DONE, makeTask, parseStatus, validSlot,
} = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function fail(code) {
    return { ok: false, error: code };
  }

  function success(line) {
    return { ok: true, line };
  }

  function register(args) {
    if (args.length !== 5) return fail("ERR SYNTAX");
    const id = canonicalId(args[0]);
    if (id === null || !validTitle(args[1])) return fail("ERR ARG");
    const priority = parseInteger(args[2]);
    const duration = parseInteger(args[3]);
    const start = parseInteger(args[4]);
    if (priority === null || duration === null || start === null) return fail("ERR ARG");
    const task = makeTask(id, args[1], priority, duration, start);
    if (task === null) return fail("ERR ARG");
    if (registry.find(id) !== undefined) return fail("ERR EXISTS");
    journal.capture(registry);
    registry.add(task);
    return success("OK REGISTER " + id);
  }

  function readChanges(task, fields) {
    const changes = {};
    for (const field of fields) {
      const pair = splitPair(field);
      if (pair === null) return null;
      const { key, value: raw } = pair;
      if (key === "title") {
        if (!validTitle(raw)) return null;
        changes.title = raw;
      } else if (key === "priority") {
        const value = parseInteger(raw);
        if (value === null || value < MIN_PRIORITY || value > MAX_PRIORITY) return null;
        changes.priority = value;
      } else if (key === "duration") {
        const value = parseInteger(raw);
        if (value === null || value < MIN_DURATION || value > MAX_DURATION) return null;
        changes.duration = value;
      } else if (key === "start") {
        const value = parseInteger(raw);
        if (value === null || value < 0 || value >= 1440) return null;
        changes.start = value;
      } else if (key === "progress") {
        const value = parseInteger(raw);
        if (value === null || value < 0 || value > 100) return null;
        changes.progress = value;
      } else if (key === "status") {
        const value = parseStatus(raw);
        if (value === null) return null;
        changes.status = value;
      } else {
        return null;
      }
    }
    const duration = changes.duration !== undefined ? changes.duration : task.duration;
    const start = changes.start !== undefined ? changes.start : task.start;
    return validSlot(duration, start) ? changes : null;
  }

  function update(args) {
    if (args.length < 2) return fail("ERR SYNTAX");
    const id = canonicalId(args[0]);
    if (id === null) return fail("ERR ARG");
    const task = registry.find(id);
    if (task === undefined) return fail("ERR NOT_FOUND");
    const changes = readChanges(task, args.slice(1));
    if (changes === null) return fail("ERR ARG");
    journal.capture(registry);
    for (const [key, value] of Object.entries(changes)) {
      task[key] = value;
    }
    if (task.status === STATUS_DONE) task.progress = 100;
    return success("OK UPDATE " + id);
  }

  function remove(args) {
    if (args.length !== 1) return fail("ERR SYNTAX");
    const id = canonicalId(args[0]);
    if (id === null) return fail("ERR ARG");
    if (registry.find(id) === undefined) return fail("ERR NOT_FOUND");
    journal.capture(registry);
    registry.remove(id);
    return success("OK REMOVE " + id);
  }

  function rollback(args) {
    if (args.length !== 1) return fail("ERR SYNTAX");
    const count = parseInteger(args[0]);
    if (count === null || count < 0) return fail("ERR ARG");
    if (count > journal.size()) return fail("ERR RANGE");
    journal.rollback(registry, count);
    return success("OK ROLLBACK n=" + count);
  }

  return { registry, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
