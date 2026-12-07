"use strict";

const { scoreOf, parseStatus, STATUS_OPEN, STATUS_DONE } = require("./domain");
const { parseInteger, splitPair, validTitle } = require("./lexer");

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function parseFilters(args) {
  const spec = {};
  for (const field of args) {
    const pair = splitPair(field);
    if (pair === null) return null;
    const { key, value: raw } = pair;
    let value;
    if (key === "status") {
      value = parseStatus(raw);
      if (value === null) return null;
    } else if (key === "priority" || key === "min_priority" || key === "max_priority") {
      value = parseInteger(raw);
      if (value === null || value < 1 || value > 5) return null;
    } else if (key === "min_score" || key === "max_score") {
      value = parseInteger(raw);
      if (value === null || value < 0 || value > 1000) return null;
    } else if (key === "start_from" || key === "start_to") {
      value = parseInteger(raw);
      if (value === null || value < 0 || value > 1440) return null;
    } else if (key === "title") {
      if (!validTitle(raw)) return null;
      value = raw;
    } else {
      return null;
    }
    spec[key] = value;
  }
  return spec;
}

function matches(task, spec) {
  const score = scoreOf(task);
  if (spec.status !== undefined && task.status !== spec.status) return false;
  if (spec.priority !== undefined && task.priority !== spec.priority) return false;
  if (spec.min_priority !== undefined && task.priority < spec.min_priority) return false;
  if (spec.max_priority !== undefined && task.priority > spec.max_priority) return false;
  if (spec.min_score !== undefined && score < spec.min_score) return false;
  if (spec.max_score !== undefined && score > spec.max_score) return false;
  if (spec.start_from !== undefined && task.start < spec.start_from) return false;
  if (spec.start_to !== undefined && task.start > spec.start_to) return false;
  if (spec.title !== undefined && task.title !== spec.title) return false;
  return true;
}

function filtered(tasks, spec) {
  return tasks.filter((task) => matches(task, spec)).sort(
    (left, right) => (left.start - right.start) || compareIds(left, right));
}

function leaderboard(tasks, limit) {
  tasks.sort((left, right) => {
    const byScore = scoreOf(right) - scoreOf(left);
    const byPriority = right.priority - left.priority;
    return byScore || byPriority || (left.start - right.start) || compareIds(left, right);
  });
  return tasks.slice(0, limit);
}

module.exports = {
  STATUS_OPEN,
  STATUS_DONE,
  parseFilters,
  matches,
  filtered,
  leaderboard,
};
