"use strict";

const { decodeInt, onlyKeys, parseNonneg } = require("./lexer");
const { makeTask, updatedTask } = require("./domain");
const { createJournal } = require("./journal");

const REGISTER_KEYS = ["id", "name", "duration", "priority", "deadline"];
const UPDATE_KEYS = ["id", "name", "duration", "priority", "deadline"];

function buildRegistered(args) {
  if (!onlyKeys(args, REGISTER_KEYS) || Object.keys(args).length !== 5) {
    return null;
  }
  const duration = parseNonneg(args.duration, 1, 100000);
  const priority = parseNonneg(args.priority, 0, 100);
  const deadline = parseNonneg(args.deadline, 0, 1000000);
  if (duration === null || priority === null || deadline === null) {
    return null;
  }
  try {
    return makeTask(args.id, args.name, duration, priority, deadline);
  } catch (error) {
    return null;
  }
}

function createOperationEngine(registry) {
  const journal = createJournal();

  function register(args) {
    const task = buildRegistered(args);
    if (task === null) {
      return ["ERR BAD_ARG"];
    }
    if (!registry.add(task)) {
      return ["ERR EXISTS"];
    }
    journal.record(registry.all());
    return [`OK REGISTER id=${task.taskId}`];
  }

  function update(args) {
    if (!onlyKeys(args, UPDATE_KEYS) || !Object.prototype.hasOwnProperty.call(args, "id")) {
      return ["ERR BAD_ARG"];
    }
    if (Object.keys(args).length < 2) {
      return ["ERR BAD_ARG"];
    }
    const task = registry.get(args.id);
    if (task === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const fields = {};
    if (Object.prototype.hasOwnProperty.call(args, "name")) {
      fields.name = args.name;
    }
    const numeric = [["duration", 1, 100000], ["priority", 0, 100], ["deadline", 0, 1000000]];
    for (let index = 0; index < numeric.length; index += 1) {
      const key = numeric[index][0];
      if (Object.prototype.hasOwnProperty.call(args, key)) {
        const value = decodeInt(args, key, true, 0, numeric[index][1], numeric[index][2]);
        if (value === null) {
          return ["ERR BAD_ARG"];
        }
        fields[key] = value;
      }
    }
    let revised;
    try {
      revised = updatedTask(task, fields);
    } catch (error) {
      return ["ERR BAD_ARG"];
    }
    registry.replace(revised);
    journal.record(registry.all());
    return [`OK UPDATE id=${revised.taskId}`];
  }

  function remove(args) {
    if (!onlyKeys(args, ["id"]) || Object.keys(args).length !== 1) {
      return ["ERR BAD_ARG"];
    }
    if (!registry.remove(args.id)) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.all());
    return [`OK REMOVE id=${args.id}`];
  }

  function rollback(args) {
    if (!onlyKeys(args, ["steps"]) || Object.keys(args).length !== 1) {
      return ["ERR BAD_ARG"];
    }
    const steps = decodeInt(args, "steps", true, 0, 1, 100000);
    if (steps === null) {
      return ["ERR BAD_ARG"];
    }
    let restored;
    try {
      restored = journal.rollback(steps);
    } catch (error) {
      return ["ERR EMPTY"];
    }
    const count = registry.restore(restored);
    return [`OK ROLLBACK steps=${steps} restored=${count}`];
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
