"use strict";

const { CommandError } = require("./lexer");
const {
  createTask, taskStatus, taskProgress, taskRemaining, addWork, replanTask,
} = require("./domain");

function createOperationEngine(registry, journal) {
  function register(id, title, priority, estimate) {
    const snapshot = registry.snapshot();
    const task = createTask(id, title, priority, estimate);
    if (!registry.add(task)) throw new CommandError("EXISTS");
    journal.record(snapshot, "REGISTER");
    return [`OK REGISTER id=${id} status=${taskStatus(task)} progress_bps=${taskProgress(task)} remaining=${taskRemaining(task)}`];
  }

  function update(id, priority, estimate) {
    const task = registry.get(id);
    if (task === undefined) throw new CommandError("NOT_FOUND");
    const snapshot = registry.snapshot();
    replanTask(task, priority, estimate);
    journal.record(snapshot, "UPDATE");
    return [`OK UPDATE id=${id} priority=${priority} estimate=${estimate} progress_bps=${taskProgress(task)} status=${taskStatus(task)}`];
  }

  function progress(id, minutes) {
    const task = registry.get(id);
    if (task === undefined) throw new CommandError("NOT_FOUND");
    const snapshot = registry.snapshot();
    addWork(task, minutes);
    journal.record(snapshot, "PROGRESS");
    return [`OK PROGRESS id=${id} status=${taskStatus(task)} progress_bps=${taskProgress(task)} remaining=${taskRemaining(task)}`];
  }

  function remove(id) {
    if (registry.get(id) === undefined) throw new CommandError("NOT_FOUND");
    const snapshot = registry.snapshot();
    registry.remove(id);
    journal.record(snapshot, "REMOVE");
    return [`OK REMOVE id=${id}`];
  }

  function rollback(amount) {
    const result = journal.rollback(amount, registry);
    return [`OK ROLLBACK n=${result.undone} remaining_history=${result.remaining}`];
  }

  return { register, update, progress, remove, rollback };
}

module.exports = { createOperationEngine };
