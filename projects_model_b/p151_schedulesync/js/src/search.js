'use strict';
// Predicate filtering, deterministic sorting, and limited schedule views.
const {
  MAX_PRIORITY, MAX_START, MIN_PRIORITY, STATUSES, formatTask,
} = require('./domain');
const { parseUint } = require('./lexer');

const FILTER_KEYS = ['status', 'priority', 'min_priority', 'max_priority',
  'from', 'to', 'sort', 'limit'];

function bounded(pairs, key, low, high, fallback) {
  if (!(key in pairs)) {
    return { value: fallback, error: null };
  }
  const value = parseUint(pairs[key]);
  if (value === null) {
    return { value: null, error: 'FORMAT' };
  }
  if (value < low || value > high) {
    return { value: null, error: 'RANGE' };
  }
  return { value, error: null };
}

function compareId(first, second) {
  if (first.id < second.id) {
    return -1;
  }
  if (first.id > second.id) {
    return 1;
  }
  return 0;
}

function sortTasks(tasks, mode) {
  if (mode === 'priority') {
    return tasks.slice().sort((first, second) =>
      second.priority - first.priority || first.start - second.start ||
      compareId(first, second));
  }
  if (mode === 'id') {
    return tasks.slice().sort((first, second) =>
      compareId(first, second) || first.start - second.start ||
      second.priority - first.priority);
  }
  return tasks.slice().sort((first, second) =>
    first.start - second.start || second.priority - first.priority ||
    compareId(first, second));
}

function runFilter(tasks, pairs) {
  for (const key of Object.keys(pairs)) {
    if (!FILTER_KEYS.includes(key)) {
      return ['ERR ARG'];
    }
  }
  const status = 'status' in pairs ? pairs.status : 'ALL';
  if (!STATUSES.includes(status) && status !== 'ALL') {
    return ['ERR ARG'];
  }
  const priority = bounded(pairs, 'priority', MIN_PRIORITY, MAX_PRIORITY,
    null);
  if (priority.error) {
    return ['ERR ' + priority.error];
  }
  const pmin = bounded(pairs, 'min_priority', MIN_PRIORITY, MAX_PRIORITY,
    MIN_PRIORITY);
  if (pmin.error) {
    return ['ERR ' + pmin.error];
  }
  const pmax = bounded(pairs, 'max_priority', MIN_PRIORITY, MAX_PRIORITY,
    MAX_PRIORITY);
  if (pmax.error) {
    return ['ERR ' + pmax.error];
  }
  if (pmin.value > pmax.value) {
    return ['ERR RANGE'];
  }
  const low = bounded(pairs, 'from', 0, MAX_START, 0);
  if (low.error) {
    return ['ERR ' + low.error];
  }
  const high = bounded(pairs, 'to', 0, MAX_START, MAX_START);
  if (high.error) {
    return ['ERR ' + high.error];
  }
  if (low.value > high.value) {
    return ['ERR RANGE'];
  }
  const limit = bounded(pairs, 'limit', 1, 10000, 10000);
  if (limit.error) {
    return ['ERR ' + limit.error];
  }
  const mode = 'sort' in pairs ? pairs.sort : 'start';
  if (!['start', 'priority', 'id'].includes(mode)) {
    return ['ERR ARG'];
  }
  const matched = [];
  for (const task of tasks) {
    if (status !== 'ALL' && task.status !== status) {
      continue;
    }
    if (priority.value !== null && task.priority !== priority.value) {
      continue;
    }
    if (task.priority < pmin.value || task.priority > pmax.value) {
      continue;
    }
    if (task.start < low.value || task.start > high.value) {
      continue;
    }
    matched.push(task);
  }
  const ordered = sortTasks(matched, mode).slice(0, limit.value);
  const lines = [`RESULT count=${ordered.length}`];
  for (const task of ordered) {
    lines.push(formatTask(task));
  }
  lines.push(`END count=${ordered.length}`);
  return lines;
}

module.exports = { runFilter, sortTasks };
