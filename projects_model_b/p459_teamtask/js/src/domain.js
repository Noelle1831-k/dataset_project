"use strict";

const STATUSES = ["TODO", "DOING", "REVIEW", "DONE"];
const TRANSITIONS = {
  TODO: ["DOING"],
  DOING: ["TODO", "REVIEW"],
  REVIEW: ["DOING", "DONE"],
  DONE: ["REVIEW"],
};
const UPDATE_FIELDS = ["owner", "priority", "points", "due", "status"];
const FIELD_RANGES = {
  priority: [1, 5],
  points: [0, 1000],
  due: [0, 365],
};

function buildTask(taskId, owner, priority, points, due) {
  return { taskId, owner, priority, points, due, status: "TODO" };
}

function taskRecord(task) {
  return {
    id: task.taskId, owner: task.owner, priority: task.priority,
    points: task.points, due: task.due, status: task.status,
  };
}

function restoreTask(record) {
  return {
    taskId: record.id, owner: record.owner, priority: record.priority,
    points: record.points, due: record.due, status: record.status,
  };
}

function renderTask(task) {
  return "TASK " + task.taskId + " " + task.owner + " " + task.priority + " " +
    task.points + " " + task.due + " " + task.status;
}

function validStatus(status) {
  return STATUSES.includes(status);
}

function validTransition(current, target) {
  return TRANSITIONS[current].includes(target) && current !== target;
}

module.exports = {
  STATUSES, UPDATE_FIELDS, FIELD_RANGES, buildTask, taskRecord, restoreTask,
  renderTask, validStatus, validTransition,
};
