"use strict";

const OPEN = "OPEN";
const ACTIVE = "ACTIVE";
const DONE = "DONE";
const MAX_BPS = 10000;

function statusFor(spent, estimate) {
  if (spent <= 0) return OPEN;
  if (spent >= estimate) return DONE;
  return ACTIVE;
}

function progressFor(spent, estimate) {
  if (estimate <= 0) return 0;
  return Math.min(MAX_BPS, Math.floor(spent * MAX_BPS / estimate));
}

function createTask(id, title, priority, estimate) {
  return { id, title, priority, estimate, spent: 0 };
}

function taskStatus(task) {
  return statusFor(task.spent, task.estimate);
}

function taskProgress(task) {
  return progressFor(task.spent, task.estimate);
}

function taskRemaining(task) {
  return Math.max(0, task.estimate - task.spent);
}

function addWork(task, minutes) {
  task.spent += minutes;
  return task;
}

function replanTask(task, priority, estimate) {
  task.priority = priority;
  task.estimate = estimate;
  return task;
}

function snapshotTask(task) {
  return {
    id: task.id, title: task.title, priority: task.priority,
    estimate: task.estimate, spent: task.spent,
  };
}

function restoreTask(data) {
  return {
    id: data.id, title: data.title, priority: data.priority,
    estimate: data.estimate, spent: data.spent,
  };
}

module.exports = {
  OPEN, ACTIVE, DONE, MAX_BPS, statusFor, progressFor, createTask, taskStatus,
  taskProgress, taskRemaining, addWork, replanTask, snapshotTask, restoreTask,
};
