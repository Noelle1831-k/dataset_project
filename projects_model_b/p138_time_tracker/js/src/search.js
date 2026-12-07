"use strict";

function filterCategory(tasks, selector) {
  if (selector === "ALL") {
    return tasks.slice();
  }
  return tasks.filter((task) => task.category === selector);
}

function compareRank(left, right) {
  if (left.actual !== right.actual) {
    return right.actual - left.actual;
  }
  if (left.sessions !== right.sessions) {
    return right.sessions - left.sessions;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function rankTasks(tasks) {
  return tasks.slice().sort(compareRank);
}

function topTasks(tasks, limit) {
  const ranked = rankTasks(tasks);
  const selected = [];
  for (const task of ranked) {
    if (selected.length >= limit) {
      break;
    }
    selected.push(task);
  }
  return selected;
}

function scanAlerts(tasks) {
  let count = 0;
  for (const task of tasks) {
    if (task.actual >= task.alertAt) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  filterCategory,
  rankTasks,
  topTasks,
  scanAlerts,
};
