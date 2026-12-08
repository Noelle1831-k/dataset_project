"use strict";

const { cloneTask, taskScore, taskStatus } = require("./domain");
const { parsePair, parseUint } = require("./lexer");

const FILTER_KEYS = ["status", "priority", "min_priority", "min_start",
  "max_start"];
const STATUS_VALUES = ["ANY", "PENDING", "ACTIVE", "DONE"];

function parseFilter(pairs) {
  const criteria = {
    status: "ANY", priority: null, min_priority: null,
    min_start: null, max_start: null,
  };
  const seen = new Set();
  for (const token of pairs) {
    const decoded = parsePair(token);
    if (decoded === null || seen.has(decoded.key)) {
      return { criteria: null, code: "SYNTAX" };
    }
    seen.add(decoded.key);
    if (!FILTER_KEYS.includes(decoded.key)) {
      return { criteria: null, code: "BAD_FIELD" };
    }
    if (decoded.key === "status") {
      if (!STATUS_VALUES.includes(decoded.raw)) {
        return { criteria: null, code: "BAD_FIELD" };
      }
      criteria.status = decoded.raw;
      continue;
    }
    const isPriority = decoded.key === "priority" ||
      decoded.key === "min_priority";
    const parsed = parseUint(decoded.raw, isPriority ? 1 : 0,
      isPriority ? 5 : 1440);
    if (parsed.code) {
      return { criteria: null, code: parsed.code };
    }
    criteria[decoded.key] = parsed.value;
  }
  return { criteria, code: null };
}

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function filterTasks(tasks, criteria) {
  const selected = tasks.filter((task) => {
    const status = taskStatus(task);
    if (criteria.status !== "ANY" && status !== criteria.status) {
      return false;
    }
    if (criteria.priority !== null && task.priority !== criteria.priority) {
      return false;
    }
    if (criteria.min_priority !== null &&
        task.priority < criteria.min_priority) {
      return false;
    }
    if (criteria.min_start !== null && task.start < criteria.min_start) {
      return false;
    }
    if (criteria.max_start !== null && task.start > criteria.max_start) {
      return false;
    }
    return true;
  });
  return selected.map((task) => cloneTask(task)).sort((left, right) =>
    left.start - right.start || right.priority - left.priority ||
    compareId(left.id, right.id));
}

function rankTasks(tasks, limit) {
  return tasks.map((task) => cloneTask(task)).sort((left, right) =>
    taskScore(right) - taskScore(left) || right.priority - left.priority ||
    left.start - right.start || compareId(left.id, right.id)).slice(0, limit);
}

module.exports = { parseFilter, filterTasks, rankTasks };
