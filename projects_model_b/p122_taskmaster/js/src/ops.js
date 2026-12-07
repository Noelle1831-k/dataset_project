"use strict";

const { MAX_TASKS, applyUpdate, buildTask } = require("./domain");
const { LexError, parseUint, requireKeys } = require("./lexer");

function createOperationEngine(repo, journal) {
  function record(event) {
    return journal.record(repo.encodeState(), event);
  }

  return {
    repo,
    journal,
    add(args) {
      requireKeys(args, ["title", "pri", "dur", "slot", "tag"], 4);
      if (repo.size() >= MAX_TASKS) throw new LexError("LIMIT");
      const taskId = repo.getNextId();
      const task = buildTask(taskId, args);
      repo.insert(task);
      repo.setNextId(taskId + 1);
      const rev = record(`ADD ${taskId}`);
      return `OK ADD id=${taskId} rev=${rev}`;
    },
    update(args) {
      requireKeys(args, ["id", "title", "pri", "dur", "slot", "tag", "status"], 2);
      const taskId = parseUint(args.id, 1, 999999);
      const task = repo.get(taskId);
      const fields = { ...args };
      delete fields.id;
      if (Object.keys(fields).length === 0) throw new LexError("ARG");
      const changed = applyUpdate(task, fields);
      const rev = record(`UPDATE ${taskId} fields=${changed}`);
      return `OK UPDATE id=${taskId} rev=${rev}`;
    },
    remove(args) {
      requireKeys(args, ["id"], 1);
      const taskId = parseUint(args.id, 1, 999999);
      repo.remove(taskId);
      const rev = record(`REMOVE ${taskId}`);
      return `OK REMOVE id=${taskId} rev=${rev}`;
    },
    rollback(args) {
      requireKeys(args, ["steps"], 1);
      const steps = parseUint(args.steps, 1, 999999);
      const result = journal.rollback(steps);
      repo.restoreState(result.snapshot);
      return `OK ROLLBACK steps=${steps} rev=${result.revision}`;
    },
  };
}

module.exports = { createOperationEngine };
