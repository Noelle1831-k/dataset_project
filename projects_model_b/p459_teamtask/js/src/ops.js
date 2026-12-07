"use strict";

const { UPDATE_FIELDS, FIELD_RANGES, buildTask, validStatus, validTransition } = require("./domain");
const { boundedInteger, splitAssignment, validIdentifier } = require("./lexer");

function createOperationEngine(registry, journal) {
  function create(args) {
    if (args.length !== 5) {
      return ["ERR ARGS"];
    }
    const [taskId, owner] = args;
    if (!validIdentifier(taskId) || !validIdentifier(owner)) {
      return ["ERR NAME"];
    }
    const priority = boundedInteger(args[2], 1, 5);
    if (priority.error) return ["ERR " + priority.error];
    const points = boundedInteger(args[3], 0, 1000);
    if (points.error) return ["ERR " + points.error];
    const due = boundedInteger(args[4], 0, 365);
    if (due.error) return ["ERR " + due.error];
    if (registry.exists(taskId)) {
      return ["ERR EXISTS"];
    }
    const saved = registry.snapshot();
    registry.insert(buildTask(taskId, owner, priority.value, points.value, due.value));
    journal.record(saved);
    return ["OK CREATE " + taskId];
  }

  function update(args) {
    if (args.length < 2) return ["ERR ARGS"];
    const taskId = args[0];
    if (!validIdentifier(taskId)) return ["ERR NAME"];
    const task = registry.lookup(taskId);
    if (task === undefined) return ["ERR NOTFOUND"];
    const staged = {};
    for (const token of args.slice(1)) {
      const pair = splitAssignment(token);
      if (!UPDATE_FIELDS.includes(pair.key) || Object.prototype.hasOwnProperty.call(staged, pair.key)) {
        return ["ERR ARGS"];
      }
      if (pair.key === "owner") {
        if (!validIdentifier(pair.value)) return ["ERR NAME"];
        staged.owner = pair.value;
      } else if (pair.key === "status") {
        if (!validStatus(pair.value)) return ["ERR STATUS"];
        if (!validTransition(task.status, pair.value)) return ["ERR STATE"];
        staged.status = pair.value;
      } else {
        const range = FIELD_RANGES[pair.key];
        const number = boundedInteger(pair.value, range[0], range[1]);
        if (number.error) return ["ERR " + number.error];
        staged[pair.key] = number.value;
      }
    }
    const saved = registry.snapshot();
    for (const [key, value] of Object.entries(staged)) task[key] = value;
    journal.record(saved);
    return ["OK UPDATE " + taskId];
  }

  function remove(args) {
    if (args.length !== 1) return ["ERR ARGS"];
    const taskId = args[0];
    if (!validIdentifier(taskId)) return ["ERR NAME"];
    if (!registry.exists(taskId)) return ["ERR NOTFOUND"];
    const saved = registry.snapshot();
    registry.remove(taskId);
    journal.record(saved);
    return ["OK REMOVE " + taskId];
  }

  function rollback(args) {
    if (args.length !== 1) return ["ERR ARGS"];
    const count = boundedInteger(args[0], 1, 50);
    if (count.error) return ["ERR " + count.error];
    if (journal.empty()) return ["ERR EMPTY"];
    const replay = journal.rewind(count.value);
    registry.restore(replay.snapshot);
    return ["OK ROLLBACK " + replay.actual];
  }

  return { create, update, remove, rollback };
}

module.exports = { createOperationEngine };
