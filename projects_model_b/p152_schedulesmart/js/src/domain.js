"use strict";

const LIMITS = Object.freeze({
  duration: [1, 100000], priority: [0, 100], deadline: [0, 1000000]
});

function identifierOk(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function nameOk(text) {
  if (text.length < 1 || text.length > 32) {
    return false;
  }
  return /^[A-Za-z0-9_.:+-]+$/.test(text);
}

function makeTask(taskId, name, duration, priority, deadline) {
  if (!identifierOk(taskId) || !nameOk(name)) {
    throw new Error("BAD_ARG");
  }
  if (duration < 1 || duration > 100000 || priority < 0 || priority > 100) {
    throw new Error("BAD_ARG");
  }
  if (deadline < 0 || deadline > 1000000) {
    throw new Error("BAD_ARG");
  }
  return { taskId, name, duration, priority, deadline };
}

function updatedTask(task, fields) {
  return makeTask(task.taskId,
    Object.prototype.hasOwnProperty.call(fields, "name") ? fields.name : task.name,
    Object.prototype.hasOwnProperty.call(fields, "duration") ? fields.duration : task.duration,
    Object.prototype.hasOwnProperty.call(fields, "priority") ? fields.priority : task.priority,
    Object.prototype.hasOwnProperty.call(fields, "deadline") ? fields.deadline : task.deadline);
}

function cloneTasks(tasks) {
  return tasks.map((task) => ({ ...task }));
}

function renderTask(task) {
  return `id=${task.taskId} name=${task.name} duration=${task.duration} priority=${task.priority} deadline=${task.deadline}`;
}

module.exports = { LIMITS, identifierOk, nameOk, makeTask, updatedTask, cloneTasks, renderTask };
