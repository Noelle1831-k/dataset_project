"use strict";

const { taskStatus, taskProgress } = require("./domain");

function matches(task, status, minPriority, maxPriority) {
  if (status !== "ALL" && taskStatus(task) !== status) return false;
  return task.priority >= minPriority && task.priority <= maxPriority;
}

function rankKey(left, right) {
  if (left.priority !== right.priority) return right.priority - left.priority;
  const progressDelta = taskProgress(right) - taskProgress(left);
  if (progressDelta !== 0) return progressDelta;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterTasks(tasks, status, minPriority, maxPriority, limit) {
  const selected = tasks.filter((task) => matches(task, status, minPriority, maxPriority));
  selected.sort(rankKey);
  return selected.slice(0, limit);
}

module.exports = { matches, rankKey, filterTasks };
