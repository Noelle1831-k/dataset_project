"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const TASK_FIELDS = ["mode", "id", "title", "priority", "estimate", "deadline"];
const TASK_REQUIRED = ["mode", "id"];
const ADD_FIELDS = ["title", "priority", "estimate", "deadline"];
const SLOT_FIELDS = ["id", "start", "minutes"];
const PROGRESS_FIELDS = ["id", "minutes"];
const HABIT_FIELDS = ["id", "target", "action"];
const ROLLBACK_FIELDS = ["steps"];

function hasAll(pairs, keys) {
  for (let index = 0; index < keys.length; index += 1) {
    if (!Object.prototype.hasOwnProperty.call(pairs, keys[index])) {
      return false;
    }
  }
  return true;
}

function createOperationEngine(registry, journal) {
  function task(pairs) {
    if (!lexer.hasKeys(pairs, TASK_REQUIRED, TASK_FIELDS)) {
      return ["ERR SYNTAX"];
    }
    const mode = pairs.mode;
    const taskId = pairs.id;
    if (mode !== "add" && mode !== "update" && mode !== "remove") {
      return ["ERR BAD_ARG"];
    }
    if (!lexer.validId(taskId)) {
      return ["ERR BAD_ARG"];
    }
    if (mode === "add") {
      if (!hasAll(pairs, ADD_FIELDS)) {
        return ["ERR SYNTAX"];
      }
      if (registry.getTask(taskId) !== null) {
        return ["ERR EXISTS"];
      }
      const title = pairs.title;
      const priority = lexer.toInt(pairs.priority, 1, 5);
      const estimate = lexer.toInt(pairs.estimate, 1, 480);
      const deadline = lexer.toInt(pairs.deadline, 1, 365);
      if (!lexer.validTitle(title) || priority === null || estimate === null || deadline === null) {
        return ["ERR BAD_ARG"];
      }
      journal.record(registry);
      registry.addTask(domain.createTask(taskId, title, priority, estimate, deadline));
      return ["OK TASK ADD " + taskId];
    }
    const taskEntity = registry.getTask(taskId);
    if (taskEntity === null) {
      return ["ERR NOT_FOUND"];
    }
    if (mode === "remove") {
      if (lexer.keyCount(pairs) !== 2) {
        return ["ERR SYNTAX"];
      }
      journal.record(registry);
      registry.removeTask(taskId);
      return ["OK TASK REMOVE " + taskId];
    }
    const changes = lexer.groupCount(pairs, ["mode", "id"]);
    if (changes === 0) {
      return ["ERR SYNTAX"];
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "title") && !lexer.validTitle(pairs.title)) {
      return ["ERR BAD_ARG"];
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "priority") && lexer.toInt(pairs.priority, 1, 5) === null) {
      return ["ERR BAD_ARG"];
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "estimate") && lexer.toInt(pairs.estimate, 1, 480) === null) {
      return ["ERR BAD_ARG"];
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "deadline") && lexer.toInt(pairs.deadline, 1, 365) === null) {
      return ["ERR BAD_ARG"];
    }
    journal.record(registry);
    if (Object.prototype.hasOwnProperty.call(pairs, "title")) {
      taskEntity.title = pairs.title;
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "priority")) {
      taskEntity.priority = lexer.toInt(pairs.priority, 1, 5);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "estimate")) {
      taskEntity.estimate = lexer.toInt(pairs.estimate, 1, 480);
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "deadline")) {
      taskEntity.deadline = lexer.toInt(pairs.deadline, 1, 365);
    }
    return ["OK TASK UPDATE " + taskId];
  }

  function slot(pairs) {
    if (!lexer.hasKeys(pairs, SLOT_FIELDS, SLOT_FIELDS)) {
      return ["ERR SYNTAX"];
    }
    const taskId = pairs.id;
    const start = lexer.toInt(pairs.start, 0, 1439);
    const minutes = lexer.toInt(pairs.minutes, 1, 240);
    if (!lexer.validId(taskId) || start === null || minutes === null || start + minutes > 1440) {
      return ["ERR BAD_ARG"];
    }
    if (registry.getTask(taskId) === null) {
      return ["ERR NOT_FOUND"];
    }
    if (registry.slotCount() >= 32) {
      return ["ERR CAPACITY"];
    }
    const other = registry.overlap(start, start + minutes);
    if (other !== null) {
      return ["ERR CONFLICT " + other.taskId];
    }
    journal.record(registry);
    registry.addSlot(taskId, start, minutes);
    return ["OK SLOT " + taskId + " start=" + start + " end=" + (start + minutes)];
  }

  function progress(pairs) {
    if (!lexer.hasKeys(pairs, PROGRESS_FIELDS, PROGRESS_FIELDS)) {
      return ["ERR SYNTAX"];
    }
    const taskId = pairs.id;
    const minutes = lexer.toInt(pairs.minutes, 1, 480);
    const taskEntity = registry.getTask(taskId);
    if (!lexer.validId(taskId) || minutes === null) {
      return ["ERR BAD_ARG"];
    }
    if (taskEntity === null) {
      return ["ERR NOT_FOUND"];
    }
    if (domain.taskStatus(taskEntity) === domain.DONE) {
      return ["ERR STATE"];
    }
    journal.record(registry);
    taskEntity.done += minutes;
    return ["OK PROGRESS " + taskId + " done=" + taskEntity.done + " status=" + domain.taskStatus(taskEntity)];
  }

  function habit(pairs) {
    if (!lexer.hasKeys(pairs, HABIT_FIELDS, HABIT_FIELDS)) {
      return ["ERR SYNTAX"];
    }
    const habitId = pairs.id;
    const target = lexer.toInt(pairs.target, 1, 30);
    const action = pairs.action;
    if (!lexer.validId(habitId) || target === null || (action !== domain.CHECK && action !== domain.SKIP)) {
      return ["ERR BAD_ARG"];
    }
    journal.record(registry);
    let entity = registry.getHabit(habitId);
    if (entity === null) {
      entity = domain.createHabit(habitId, target);
      registry.putHabit(entity);
    }
    entity.target = target;
    domain.recordHabit(entity, action);
    return ["OK HABIT " + habitId + " checks=" + entity.checks + " streak=" + entity.streak + " best=" + entity.best];
  }

  function rollback(pairs) {
    if (!lexer.hasKeys(pairs, ROLLBACK_FIELDS, ROLLBACK_FIELDS)) {
      return ["ERR SYNTAX"];
    }
    const steps = lexer.toInt(pairs.steps, 1, 50);
    if (steps === null) {
      return ["ERR BAD_ARG"];
    }
    if (!journal.undo(registry, steps)) {
      return ["ERR EMPTY"];
    }
    return ["OK ROLLBACK " + steps + " history=" + journal.depth()];
  }

  return {
    task,
    slot,
    progress,
    habit,
    rollback
  };
}

module.exports = { createOperationEngine, TASK_FIELDS, TASK_REQUIRED };
