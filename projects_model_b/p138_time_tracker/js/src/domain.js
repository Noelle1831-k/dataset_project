"use strict";

const { validId, validName, validCategory } = require("./lexer");

const MAX_TASKS = 512;
const STATUS = Object.freeze({
  READY: "READY",
  RUNNING: "RUNNING",
  ALERT: "ALERT",
});

function makeTask(taskId, name, category, budget, alertAt) {
  return {
    id: taskId,
    name,
    category,
    budget,
    alertAt,
    actual: 0,
    sessions: 0,
    running: false,
    started: -1,
  };
}

function validRegistration(taskId, name, category, budget, alertAt) {
  if (!validId(taskId) || !validName(name) || !validCategory(category)) {
    return false;
  }
  if (budget < 1 || budget > 1000000) {
    return false;
  }
  return alertAt >= 0 && alertAt <= budget;
}

function isAlerting(task) {
  return task.actual >= task.alertAt;
}

function statusOf(task) {
  if (task.running) {
    return STATUS.RUNNING;
  }
  if (isAlerting(task)) {
    return STATUS.ALERT;
  }
  return STATUS.READY;
}

function cloneTask(task) {
  return Object.assign({}, task);
}

function restoreTask(record) {
  return Object.assign({}, record);
}

module.exports = {
  MAX_TASKS,
  STATUS,
  makeTask,
  validRegistration,
  isAlerting,
  statusOf,
  cloneTask,
  restoreTask,
};
