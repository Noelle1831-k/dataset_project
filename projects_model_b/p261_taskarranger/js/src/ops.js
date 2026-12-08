"use strict";

const { CliError, parseIntStrict } = require("./lexer");
const { buildTask, decodeUpdate, assignField, parseCategory } = require("./domain");

function createEngine(repository, journal) {
  function register(fields) {
    const task = buildTask(fields);
    if (repository.get(task.id) !== undefined) {
      throw new CliError("DUPLICATE");
    }
    journal.capture(repository);
    repository.add(task);
    return [`OK REGISTER id=${task.id} total=${repository.count()}`];
  }

  function update(fields) {
    const taskId = parseIntStrict(fields.id || "", 1, 999999);
    const key = fields.key || "";
    const value = fields.value || "";
    const task = repository.get(taskId);
    if (task === undefined) {
      throw new CliError("NOT_FOUND");
    }
    const decoded = decodeUpdate(key, value);
    journal.capture(repository);
    assignField(task, key, decoded);
    return [`OK UPDATE id=${taskId} key=${key} total=${repository.count()}`];
  }

  function remove(fields) {
    const taskId = parseIntStrict(fields.id || "", 1, 999999);
    if (repository.get(taskId) === undefined) {
      throw new CliError("NOT_FOUND");
    }
    journal.capture(repository);
    repository.remove(taskId);
    return [`OK REMOVE id=${taskId} total=${repository.count()}`];
  }

  function schedule(fields) {
    const capacity = parseIntStrict(fields.capacity || "", 1, 10080);
    const category = fields.category === undefined ? null : parseCategory(fields.category);
    const candidates = repository.tasks().filter((task) => {
      return task.status === "PENDING" && (category === null || task.category === category);
    });
    candidates.sort((left, right) => {
      return (right.priority - left.priority) || (left.deadline - right.deadline) ||
        (left.duration - right.duration) || (left.id - right.id);
    });
    const chosen = [];
    let cursor = 0;
    for (const task of candidates) {
      if (task.duration > capacity - cursor) {
        continue;
      }
      chosen.push({ task, start: cursor });
      cursor += task.duration;
    }
    if (chosen.length > 0) {
      journal.capture(repository);
      for (const item of chosen) {
        item.task.status = "PLANNED";
        item.task.start = item.start;
      }
    }
    const lines = [`OK SCHEDULE count=${chosen.length} used=${cursor} remaining=${capacity - cursor}`];
    for (const item of chosen) {
      lines.push(`PLAN id=${item.task.id} start=${item.start} ` +
        `end=${item.start + item.task.duration} priority=${item.task.priority}`);
    }
    return lines;
  }

  function rollback(fields) {
    const steps = parseIntStrict(fields.steps || "", 1, 64);
    const total = journal.rollback(repository, steps);
    return [`OK ROLLBACK steps=${steps} total=${total}`];
  }

  return { repository, register, update, remove, schedule, rollback };
}

module.exports = { createEngine };
