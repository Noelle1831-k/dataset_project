"use strict";

const history = require("./history");
const store = require("./store");
const parser = require("./parser");

const ID_HIGH = 1000000;
const TITLE_LIMIT = 32;

function applyAdd(state, tokens) {
  if (tokens.length !== 7) {
    return "ERR SYNTAX";
  }
  const [taskId, idError] = parser.parseDomain(tokens[1], 1, ID_HIGH);
  if (idError !== null) {
    return idError;
  }
  if (!parser.isWord(tokens[2], TITLE_LIMIT) || !parser.isWord(tokens[3], TITLE_LIMIT)) {
    return "ERR ARG";
  }
  const [priority, priorityError] = parser.parseDomain(tokens[4], 1, 5);
  if (priorityError !== null) {
    return priorityError;
  }
  const [deadline, deadlineError] = parser.parseDomain(tokens[5], 0, 100000);
  if (deadlineError !== null) {
    return deadlineError;
  }
  const [effort, effortError] = parser.parseDomain(tokens[6], 1, 10000);
  if (effortError !== null) {
    return effortError;
  }
  if (store.findTask(state, taskId) !== null) {
    return "ERR EXISTS";
  }
  if (store.countTasks(state) >= store.MAX_TASKS) {
    return "ERR CAPACITY";
  }
  const task = store.makeTask(taskId, tokens[2], tokens[3], priority, deadline, effort);
  store.insertTask(state, task);
  history.record(state, ["ADD", taskId]);
  return "OK ADD " + taskId;
}

function applyUpdate(state, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const [taskId, idError] = parser.parseDomain(tokens[1], 1, ID_HIGH);
  if (idError !== null) {
    return idError;
  }
  const [priority, priorityError] = parser.parseDomain(tokens[2], 1, 5);
  if (priorityError !== null) {
    return priorityError;
  }
  const [deadline, deadlineError] = parser.parseDomain(tokens[3], 0, 100000);
  if (deadlineError !== null) {
    return deadlineError;
  }
  const [effort, effortError] = parser.parseDomain(tokens[4], 1, 10000);
  if (effortError !== null) {
    return effortError;
  }
  const task = store.findTask(state, taskId);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  history.record(state, ["UPDATE", taskId, task.priority, task.deadline, task.effort]);
  task.priority = priority;
  task.deadline = deadline;
  task.effort = effort;
  return "OK UPDATE " + taskId;
}

function applyAssign(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const [taskId, idError] = parser.parseDomain(tokens[1], 1, ID_HIGH);
  if (idError !== null) {
    return idError;
  }
  if (!parser.isWord(tokens[2], TITLE_LIMIT)) {
    return "ERR ARG";
  }
  const task = store.findTask(state, taskId);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  history.record(state, ["ASSIGN", taskId, task.assignee]);
  task.assignee = tokens[2];
  return "OK ASSIGN " + taskId;
}

function applyProgress(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const [taskId, idError] = parser.parseDomain(tokens[1], 1, ID_HIGH);
  if (idError !== null) {
    return idError;
  }
  const [percent, percentError] = parser.parseDomain(tokens[2], 0, 100);
  if (percentError !== null) {
    return percentError;
  }
  const task = store.findTask(state, taskId);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  history.record(state, ["PROGRESS", taskId, task.progress]);
  task.progress = percent;
  return "OK PROGRESS " + taskId;
}

function applyDel(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const [taskId, idError] = parser.parseDomain(tokens[1], 1, ID_HIGH);
  if (idError !== null) {
    return idError;
  }
  const index = store.findIndex(state, taskId);
  if (index < 0) {
    return "ERR NOTFOUND";
  }
  const task = store.removeAt(state, index);
  history.record(state, ["DEL", taskId, store.snapshot(task)]);
  return "OK DEL " + taskId;
}

module.exports = { applyAdd, applyUpdate, applyAssign, applyProgress, applyDel };
