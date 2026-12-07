"use strict";

const { parseInteger, validId, validTitle } = require("./parser");
const { Task } = require("./store");

function addTask(store, history, parts) {
  if (parts.length !== 6) {
    return "ERR ARGS";
  }
  const taskId = parts[1];
  const title = parts[2];
  if (!validId(taskId) || !validTitle(title)) {
    return "ERR NUM";
  }
  let priority;
  let duration;
  let deadline;
  try {
    priority = parseInteger(parts[3]);
    duration = parseInteger(parts[4]);
    deadline = parseInteger(parts[5]);
  } catch (error) {
    return "ERR NUM";
  }
  if (priority < 1 || priority > 5) {
    return "ERR DOMAIN";
  }
  if (duration < 1 || duration > 480) {
    return "ERR DOMAIN";
  }
  if (deadline < 0 || deadline > 1000000) {
    return "ERR DOMAIN";
  }
  if (store.exists(taskId)) {
    return "ERR EXISTS";
  }
  store.insert(new Task(taskId, title, priority, duration, deadline, 0));
  history.record("ADD", null, taskId);
  return "OK ADD " + taskId;
}

function updateTask(store, history, parts) {
  if (parts.length !== 5) {
    return "ERR ARGS";
  }
  const taskId = parts[1];
  if (!validId(taskId)) {
    return "ERR NUM";
  }
  let priority;
  let duration;
  let deadline;
  try {
    priority = parseInteger(parts[2]);
    duration = parseInteger(parts[3]);
    deadline = parseInteger(parts[4]);
  } catch (error) {
    return "ERR NUM";
  }
  if (priority < 1 || priority > 5) {
    return "ERR DOMAIN";
  }
  if (duration < 1 || duration > 480) {
    return "ERR DOMAIN";
  }
  if (deadline < 0 || deadline > 1000000) {
    return "ERR DOMAIN";
  }
  const task = store.get(taskId);
  if (task === undefined) {
    return "ERR NOT_FOUND";
  }
  const before = task.clone();
  task.priority = priority;
  task.duration = duration;
  task.deadline = deadline;
  history.record("UPDATE", before, taskId);
  return "OK UPDATE " + taskId;
}

function deleteTask(store, history, parts) {
  if (parts.length !== 2) {
    return "ERR ARGS";
  }
  const taskId = parts[1];
  if (!validId(taskId)) {
    return "ERR NUM";
  }
  const task = store.get(taskId);
  if (task === undefined) {
    return "ERR NOT_FOUND";
  }
  const before = task.clone();
  store.remove(taskId);
  history.record("DEL", before, taskId);
  return "OK DEL " + taskId;
}

function setProgress(store, history, parts) {
  if (parts.length !== 3) {
    return "ERR ARGS";
  }
  const taskId = parts[1];
  if (!validId(taskId)) {
    return "ERR NUM";
  }
  let percent;
  try {
    percent = parseInteger(parts[2]);
  } catch (error) {
    return "ERR NUM";
  }
  if (percent < 0 || percent > 100) {
    return "ERR DOMAIN";
  }
  const task = store.get(taskId);
  if (task === undefined) {
    return "ERR NOT_FOUND";
  }
  const before = task.clone();
  task.progress = percent;
  history.record("PROGRESS", before, taskId);
  return "OK PROGRESS " + taskId + " " + percent + " " + task.status();
}

module.exports = { addTask, updateTask, deleteTask, setProgress };
