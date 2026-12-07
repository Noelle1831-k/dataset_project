'use strict';
// Schedule entities, constants, builders, and invariant checks.
const { parseUint, validToken } = require('./lexer');

const PLANNED = 'PLANNED';
const DONE = 'DONE';
const SKIPPED = 'SKIPPED';
const STATUSES = Object.freeze([PLANNED, DONE, SKIPPED]);
const MIN_PRIORITY = 1;
const MAX_PRIORITY = 5;
const MIN_START = 0;
const MAX_START = 1439;
const MIN_DURATION = 1;
const MAX_DURATION = 480;
const TRANSITIONS = {
  PLANNED: [PLANNED, DONE, SKIPPED],
  DONE: [PLANNED, DONE],
  SKIPPED: [PLANNED, SKIPPED],
};
const REQUIRED = ['id', 'title', 'priority', 'start', 'duration'];

function createTask(id, title, priority, start, duration, status) {
  return { id, title, priority, start, duration, status };
}

function cloneTask(task) {
  return createTask(task.id, task.title, task.priority, task.start,
    task.duration, task.status);
}

function buildTask(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!REQUIRED.includes(key)) {
      return { task: null, error: 'ARG' };
    }
  }
  for (const key of REQUIRED) {
    if (!(key in pairs)) {
      return { task: null, error: 'ARG' };
    }
  }
  if (!validToken(pairs.id, 20) || !validToken(pairs.title, 24)) {
    return { task: null, error: 'ARG' };
  }
  const values = {};
  for (const key of ['priority', 'start', 'duration']) {
    const number = parseUint(pairs[key]);
    if (number === null) {
      return { task: null, error: 'FORMAT' };
    }
    values[key] = number;
  }
  if (values.priority < MIN_PRIORITY || values.priority > MAX_PRIORITY) {
    return { task: null, error: 'RANGE' };
  }
  if (values.start < MIN_START || values.start > MAX_START) {
    return { task: null, error: 'RANGE' };
  }
  if (values.duration < MIN_DURATION || values.duration > MAX_DURATION) {
    return { task: null, error: 'RANGE' };
  }
  return {
    task: createTask(pairs.id, pairs.title, values.priority, values.start,
      values.duration, PLANNED),
    error: null,
  };
}

function updateTask(task, pairs) {
  const allowed = ['title', 'priority', 'start', 'duration', 'status'];
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      return { task: null, error: 'ARG' };
    }
  }
  if (Object.keys(pairs).length === 0) {
    return { task: null, error: 'ARG' };
  }
  const result = cloneTask(task);
  if ('title' in pairs) {
    if (!validToken(pairs.title, 24)) {
      return { task: null, error: 'ARG' };
    }
    result.title = pairs.title;
  }
  for (const key of ['priority', 'start', 'duration']) {
    if (!(key in pairs)) {
      continue;
    }
    const value = parseUint(pairs[key]);
    if (value === null) {
      return { task: null, error: 'FORMAT' };
    }
    result[key] = value;
  }
  if (result.priority < MIN_PRIORITY || result.priority > MAX_PRIORITY) {
    return { task: null, error: 'RANGE' };
  }
  if (result.start < MIN_START || result.start > MAX_START) {
    return { task: null, error: 'RANGE' };
  }
  if (result.duration < MIN_DURATION || result.duration > MAX_DURATION) {
    return { task: null, error: 'RANGE' };
  }
  let finalStatus = result.status;
  if ('status' in pairs) {
    finalStatus = pairs.status;
    if (!STATUSES.includes(finalStatus)) {
      return { task: null, error: 'ARG' };
    }
    if (!TRANSITIONS[task.status].includes(finalStatus)) {
      return { task: null, error: 'STATE' };
    }
    result.status = finalStatus;
  }
  const moved = ['priority', 'start', 'duration'].some(key => key in pairs);
  if (moved && finalStatus !== PLANNED) {
    return { task: null, error: 'STATE' };
  }
  return { task: result, error: null };
}

function overlaps(first, second) {
  if (first.status !== PLANNED || second.status !== PLANNED) {
    return false;
  }
  return first.start < second.start + second.duration &&
    second.start < first.start + first.duration;
}

function formatTask(task) {
  return `TASK id=${task.id} title=${task.title} priority=${task.priority} ` +
    `start=${task.start} duration=${task.duration} status=${task.status}`;
}

module.exports = {
  PLANNED, DONE, SKIPPED, STATUSES, MIN_PRIORITY, MAX_PRIORITY, MIN_START,
  MAX_START, MIN_DURATION, MAX_DURATION, createTask, cloneTask, buildTask,
  updateTask, overlaps, formatTask,
};
