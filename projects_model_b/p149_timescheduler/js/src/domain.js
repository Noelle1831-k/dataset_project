"use strict";

const STATUSES = ["PENDING", "ACTIVE", "DONE"];
const PRIORITY_MIN = 0;
const PRIORITY_MAX = 100;
const DURATION_MIN = 1;
const DURATION_MAX = 1440;
const DAY_MINUTES = 1440;

function createTask(taskId, title, priority, duration) {
  return {
    taskId,
    title,
    priority,
    duration,
    status: "PENDING",
    start: -1,
  };
}

function cloneTask(task) {
  return { ...task };
}

function isScheduled(task) {
  return task.start >= 0;
}

function taskEnd(task) {
  return isScheduled(task) ? task.start + task.duration : -1;
}

function normalizeStatus(value) {
  const upper = value.toUpperCase();
  if (!STATUSES.includes(upper)) throw new Error("RANGE");
  return upper;
}

function intervalsOverlap(firstStart, firstEnd, secondStart, secondEnd) {
  return firstStart < secondEnd && secondStart < firstEnd;
}

function taskConflicts(task, other) {
  if (!isScheduled(task) || !isScheduled(other)) return false;
  return intervalsOverlap(task.start, taskEnd(task), other.start, taskEnd(other));
}

function renderTask(task) {
  const start = isScheduled(task) ? String(task.start) : "none";
  return (
    "id=" + task.taskId + " title=" + task.title +
    " priority=" + task.priority + " duration=" + task.duration +
    " status=" + task.status + " start=" + start
  );
}

module.exports = {
  STATUSES,
  PRIORITY_MIN,
  PRIORITY_MAX,
  DURATION_MIN,
  DURATION_MAX,
  DAY_MINUTES,
  createTask,
  cloneTask,
  isScheduled,
  taskEnd,
  normalizeStatus,
  taskConflicts,
  renderTask,
};
