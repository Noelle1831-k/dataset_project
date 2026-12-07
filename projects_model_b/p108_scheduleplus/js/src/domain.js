"use strict";

const STATUS_PENDING = "pending";
const STATUS_ACTIVE = "active";
const STATUS_DONE = "done";
const STATUSES = [STATUS_PENDING, STATUS_ACTIVE, STATUS_DONE];

const LIMITS = {
  dur: [1, 600],
  pri: [0, 100],
  start: [0, 10080],
  progress: [0, 100],
  title: 24,
  tag: 16,
};

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function taskStatus(task) {
  if (task.progress >= LIMITS.progress[1]) {
    return STATUS_DONE;
  }
  if (task.progress > 0) {
    return STATUS_ACTIVE;
  }
  return STATUS_PENDING;
}

function createTask(fields) {
  const task = {
    id: fields.id,
    title: fields.title,
    dur: fields.dur,
    pri: fields.pri,
    start: fields.start,
    progress: fields.progress === undefined ? 0 : fields.progress,
    tag: fields.tag === undefined ? "general" : fields.tag,
  };
  if (task.dur < LIMITS.dur[0] || task.dur > LIMITS.dur[1]) {
    throw new DomainError("BAD_ARG");
  }
  if (task.pri < LIMITS.pri[0] || task.pri > LIMITS.pri[1]) {
    throw new DomainError("BAD_ARG");
  }
  if (task.start < LIMITS.start[0] || task.start > LIMITS.start[1]) {
    throw new DomainError("BAD_ARG");
  }
  return task;
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    dur: task.dur,
    pri: task.pri,
    start: task.start,
    progress: task.progress,
    tag: task.tag,
  };
}

function applyProgress(task, progress) {
  if (progress < LIMITS.progress[0] || progress > LIMITS.progress[1]) {
    throw new DomainError("BAD_ARG");
  }
  return Object.assign({}, task, { progress });
}

function rankCompare(left, right) {
  if (left.pri !== right.pri) {
    return right.pri - left.pri;
  }
  if (left.dur !== right.dur) {
    return left.dur - right.dur;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

module.exports = {
  STATUS_PENDING,
  STATUS_ACTIVE,
  STATUS_DONE,
  STATUSES,
  LIMITS,
  DomainError,
  taskStatus,
  createTask,
  cloneTask,
  applyProgress,
  rankCompare,
};
