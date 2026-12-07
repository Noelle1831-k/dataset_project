"use strict";

const { renderTask } = require("./domain");

function primaryValue(task, sortKey) {
  if (sortKey === "title") return task.title;
  if (sortKey === "priority") return task.priority;
  if (sortKey === "duration") return task.duration;
  if (sortKey === "start") return task.start;
  return task.taskId;
}

function compareValues(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function selectTasks(tasks, criteria) {
  const selected = [];
  const pmin = criteria.pmin === undefined ? 0 : criteria.pmin;
  const pmax = criteria.pmax === undefined ? 100 : criteria.pmax;
  for (const task of tasks) {
    if (criteria.status !== undefined && task.status !== criteria.status) continue;
    if (task.priority < pmin || task.priority > pmax) continue;
    if (criteria.scheduled === true && task.start < 0) continue;
    if (criteria.scheduled === false && task.start >= 0) continue;
    selected.push(task);
  }
  return selected;
}

function orderTasks(tasks, sortKey, order) {
  return tasks.slice().sort((left, right) => {
    const primary = compareValues(primaryValue(left, sortKey), primaryValue(right, sortKey));
    const directed = order === "desc" ? -primary : primary;
    if (directed !== 0) return directed;
    return compareValues(left.taskId, right.taskId);
  });
}

function filterLines(tasks, criteria) {
  const sortKey = criteria.sort === undefined ? "id" : criteria.sort;
  const order = criteria.order === undefined ? "asc" : criteria.order;
  const limit = criteria.limit === undefined ? 100 : criteria.limit;
  return orderTasks(selectTasks(tasks, criteria), sortKey, order)
    .slice(0, limit)
    .map((task) => renderTask(task));
}

function leaderboardLines(tasks, count) {
  const ordered = tasks.slice().sort((left, right) => {
    if (left.priority !== right.priority) return right.priority - left.priority;
    if (left.duration !== right.duration) return left.duration - right.duration;
    return compareValues(left.taskId, right.taskId);
  });
  return ordered.slice(0, count).map((task, index) =>
    "rank=" + (index + 1) + " id=" + task.taskId +
    " priority=" + task.priority + " duration=" + task.duration
  );
}

module.exports = { selectTasks, orderTasks, filterLines, leaderboardLines };
