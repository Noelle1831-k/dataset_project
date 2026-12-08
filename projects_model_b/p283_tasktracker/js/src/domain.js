"use strict";

const LIMITS = Object.freeze({
  minPriority: 1, maxPriority: 5, minDuration: 1, maxDuration: 480,
  minStart: 0, maxMinute: 1440, minProgress: 0, maxProgress: 100,
});

function validAtom(text, limit) {
  if (text.length < 1 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function createTask(id, title, priority, duration, start, progress) {
  return { id, title, priority, duration, start, progress };
}

function cloneTask(task) {
  return createTask(task.id, task.title, task.priority, task.duration,
    task.start, task.progress);
}

function taskEnd(task) {
  return task.start + task.duration;
}

function taskStatus(task) {
  if (task.progress === 0) {
    return "PENDING";
  }
  if (task.progress >= 100) {
    return "DONE";
  }
  return "ACTIVE";
}

function taskScore(task) {
  return task.priority * 10000 + task.progress * 100 +
    (LIMITS.maxMinute - taskEnd(task));
}

function overlaps(left, right) {
  return left.start < taskEnd(right) && right.start < taskEnd(left);
}

function validateTask(task) {
  if (task.priority < LIMITS.minPriority || task.priority > LIMITS.maxPriority) {
    return "RANGE";
  }
  if (task.duration < LIMITS.minDuration || task.duration > LIMITS.maxDuration) {
    return "RANGE";
  }
  if (task.start < LIMITS.minStart || task.start > LIMITS.maxMinute) {
    return "RANGE";
  }
  if (task.progress < LIMITS.minProgress || task.progress > LIMITS.maxProgress) {
    return "RANGE";
  }
  if (taskEnd(task) > LIMITS.maxMinute) {
    return "RANGE";
  }
  return null;
}

module.exports = {
  LIMITS, validAtom, createTask, cloneTask, taskEnd, taskStatus,
  taskScore, overlaps, validateTask,
};
