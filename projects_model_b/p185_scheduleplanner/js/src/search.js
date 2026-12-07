"use strict";

const { ProtocolError, decodeInt, requireKeys } = require("./lexer");
const { computeScore } = require("./domain");

const FILTER_KEYS = [
  "id", "priority", "category", "min_effort", "max_effort",
  "min_deadline", "max_deadline", "sort", "order", "limit",
];
const SORT_FIELDS = ["score", "id", "priority", "effort", "deadline"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function matches(task, args) {
  if (Object.hasOwn(args, "id") && task.taskId !== args.id) {
    return false;
  }
  if (Object.hasOwn(args, "priority") && task.priority !== decodeInt(args, "priority")) {
    return false;
  }
  if (Object.hasOwn(args, "category") && task.category !== args.category) {
    return false;
  }
  if (Object.hasOwn(args, "min_effort") && task.effort < decodeInt(args, "min_effort")) {
    return false;
  }
  if (Object.hasOwn(args, "max_effort") && task.effort > decodeInt(args, "max_effort")) {
    return false;
  }
  if (Object.hasOwn(args, "min_deadline") && task.deadline < decodeInt(args, "min_deadline")) {
    return false;
  }
  if (Object.hasOwn(args, "max_deadline") && task.deadline > decodeInt(args, "max_deadline")) {
    return false;
  }
  return true;
}

function filterTasks(tasks, args) {
  requireKeys(args, FILTER_KEYS, []);
  const sortKey = args.sort || "id";
  const order = args.order || "asc";
  if (!SORT_FIELDS.includes(sortKey) || !["asc", "desc"].includes(order)) {
    throw new ProtocolError("DOMAIN");
  }
  let limit = 100;
  if (Object.hasOwn(args, "limit")) {
    limit = decodeInt(args, "limit");
    if (limit < 1 || limit > 100) {
      throw new ProtocolError("DOMAIN");
    }
  }
  const selected = tasks.filter((task) => matches(task, args));
  selected.sort((left, right) => compareText(left.taskId, right.taskId));
  selected.sort((left, right) => {
    let leftKey;
    let rightKey;
    if (sortKey === "score") {
      leftKey = computeScore(left);
      rightKey = computeScore(right);
    } else if (sortKey === "id") {
      return order === "desc" ? compareText(right.taskId, left.taskId)
        : compareText(left.taskId, right.taskId);
    } else {
      leftKey = left[sortKey];
      rightKey = right[sortKey];
    }
    return order === "desc" ? rightKey - leftKey : leftKey - rightKey;
  });
  return selected.slice(0, limit);
}

function leaderboard(tasks, k) {
  const ranked = tasks.slice();
  ranked.sort((left, right) => compareText(left.taskId, right.taskId));
  ranked.sort((left, right) => computeScore(right) - computeScore(left));
  return ranked.slice(0, k);
}

module.exports = { filterTasks, leaderboard };
