"use strict";

const STATUS_OPEN = 0;
const STATUS_DONE = 1;
const STATUS_NAMES = ["OPEN", "DONE"];
const DAY_MINUTES = 1440;
const MIN_PRIORITY = 1;
const MAX_PRIORITY = 5;
const MIN_DURATION = 1;
const MAX_DURATION = 240;

function validSlot(duration, start) {
  return MIN_DURATION <= duration && duration <= MAX_DURATION &&
    0 <= start && start < DAY_MINUTES && start + duration <= DAY_MINUTES;
}

function makeTask(id, title, priority, duration, start) {
  if (priority < MIN_PRIORITY || priority > MAX_PRIORITY || !validSlot(duration, start)) {
    return null;
  }
  return {
    id,
    title,
    priority,
    duration,
    start,
    status: STATUS_OPEN,
    progress: 0,
  };
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    priority: task.priority,
    duration: task.duration,
    start: task.start,
    status: task.status,
    progress: task.progress,
  };
}

function endOf(task) {
  return task.start + task.duration;
}

function scoreOf(task) {
  const base = task.progress * (6 - task.priority);
  return base + (task.status === STATUS_DONE ? 50 : 0);
}

function statusName(status) {
  return STATUS_NAMES[status] || "OPEN";
}

function parseStatus(text) {
  const upper = text.toUpperCase();
  if (upper === "OPEN") return STATUS_OPEN;
  if (upper === "DONE") return STATUS_DONE;
  return null;
}

module.exports = {
  STATUS_OPEN,
  STATUS_DONE,
  DAY_MINUTES,
  MIN_PRIORITY,
  MAX_PRIORITY,
  MIN_DURATION,
  MAX_DURATION,
  validSlot,
  makeTask,
  cloneTask,
  endOf,
  scoreOf,
  statusName,
  parseStatus,
};
