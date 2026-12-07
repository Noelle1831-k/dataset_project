"use strict";

const { ProtocolError, decodeInt, requireKeys } = require("./lexer");
const { changedTask, computeScore, taskFromArgs } = require("./domain");

const REGISTER_KEYS = ["id", "priority", "effort", "deadline", "category"];
const UPDATE_KEYS = ["id", "priority", "effort", "deadline", "category"];

function createOperations(registry, journal) {
  function register(args) {
    requireKeys(args, REGISTER_KEYS, REGISTER_KEYS);
    if (registry.contains(args.id)) {
      throw new ProtocolError("CONFLICT");
    }
    const task = taskFromArgs(args);
    journal.record(registry.snapshot());
    registry.insert(task);
    registry.advance();
    return `OK REGISTER id=${task.taskId} score=${computeScore(task)}`;
  }

  function update(args) {
    requireKeys(args, UPDATE_KEYS, ["id"]);
    if (Object.keys(args).length === 1) {
      throw new ProtocolError("ARG");
    }
    const task = registry.get(args.id);
    if (task === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    const revised = changedTask(task, args);
    journal.record(registry.snapshot());
    registry.replace(revised);
    registry.advance();
    return `OK UPDATE id=${revised.taskId} score=${computeScore(revised)}`;
  }

  function remove(args) {
    requireKeys(args, ["id"], ["id"]);
    const task = registry.get(args.id);
    if (task === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    registry.remove(task.taskId);
    registry.advance();
    return `OK REMOVE id=${task.taskId}`;
  }

  function rollback(args) {
    requireKeys(args, ["steps"], []);
    const steps = Object.hasOwn(args, "steps") ? decodeInt(args, "steps") : 1;
    const saved = journal.rewind(steps);
    registry.restore(saved);
    return `OK ROLLBACK steps=${steps} version=${saved.version} count=${saved.tasks.size}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
