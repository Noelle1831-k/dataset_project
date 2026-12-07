"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function createOperationEngine(registry, journal) {
  function register(values) {
    const required = ["id", "owner", "priority", "effort", "due"];
    const err = lexer.requireKeys(values, required, required);
    if (err) return { error: err, message: "" };
    const taskId = lexer.parseId(values.id);
    const owner = lexer.parseOwner(values.owner);
    const priority = lexer.parseInteger(values.priority, 1, 5);
    const effort = lexer.parseInteger(values.effort, 15, 480);
    const due = lexer.parseInteger(values.due, 1, 365);
    if ([taskId, owner, priority, effort, due].includes(null)) {
      return { error: "RANGE", message: "" };
    }
    if (registry.get(taskId)) {
      return { error: "DUPLICATE", message: "" };
    }
    journal.record("REGISTER", registry);
    registry.add(domain.makeTask(taskId, owner, priority, effort, due));
    return { error: "", message: `OK REGISTER id=${taskId} status=PENDING` };
  }

  function update(values) {
    const err = lexer.requireKeys(values, ["id"], ["id", "priority", "effort", "due", "progress"]);
    if (err) return { error: err, message: "" };
    const taskId = lexer.parseId(values.id);
    if (taskId === null) return { error: "RANGE", message: "" };
    const changes = {};
    if ("priority" in values) changes.priority = lexer.parseInteger(values.priority, 1, 5);
    if ("effort" in values) changes.effort = lexer.parseInteger(values.effort, 15, 480);
    if ("due" in values) changes.due = lexer.parseInteger(values.due, 1, 365);
    if ("progress" in values) changes.progress = lexer.parseInteger(values.progress, 0, 100);
    if (!domain.validChanges(changes)) return { error: "ARG", message: "" };
    if (Object.keys(changes).some((key) => changes[key] === null)) {
      return { error: "RANGE", message: "" };
    }
    const task = registry.get(taskId);
    if (!task) return { error: "NOT_FOUND", message: "" };
    journal.record("UPDATE", registry);
    const updated = domain.updateTask(task, changes);
    registry.tasks[taskId] = updated;
    return { error: "", message: `OK UPDATE id=${taskId} status=${domain.taskStatus(updated)} progress=${updated.progress}` };
  }

  function assign(values) {
    const err = lexer.requireKeys(values, ["id", "owner"], ["id", "owner"]);
    if (err) return { error: err, message: "" };
    const taskId = lexer.parseId(values.id);
    const owner = lexer.parseOwner(values.owner);
    if (taskId === null || owner === null) return { error: "RANGE", message: "" };
    const task = registry.get(taskId);
    if (!task) return { error: "NOT_FOUND", message: "" };
    journal.record("ASSIGN", registry);
    const oldOwner = task.owner;
    task.owner = owner;
    registry.reindex(taskId, oldOwner);
    return { error: "", message: `OK ASSIGN id=${taskId} owner=${owner}` };
  }

  function progress(values) {
    const err = lexer.requireKeys(values, ["id", "delta"], ["id", "delta"]);
    if (err) return { error: err, message: "" };
    const taskId = lexer.parseId(values.id);
    const delta = lexer.parseInteger(values.delta, -100, 100);
    if (taskId === null || delta === null) return { error: "RANGE", message: "" };
    const task = registry.get(taskId);
    if (!task) return { error: "NOT_FOUND", message: "" };
    journal.record("PROGRESS", registry);
    const oldProgress = task.progress;
    task.progress = Math.max(0, Math.min(100, oldProgress + delta));
    const applied = task.progress - oldProgress;
    return { error: "", message: `OK PROGRESS id=${taskId} progress=${task.progress} status=${domain.taskStatus(task)} applied=${applied}` };
  }

  return { register, update, assign, progress, journal, registry };
}


module.exports = { createOperationEngine };
