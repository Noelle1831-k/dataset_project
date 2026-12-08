"use strict";

const { isLate, scoreOf } = require("./domain");

function compareTasks(left, right) {
  const scoreDiff = scoreOf(right) - scoreOf(left);
  if (scoreDiff !== 0) {
    return scoreDiff;
  }
  if (left.prio !== right.prio) {
    return right.prio - left.prio;
  }
  if (left.due !== right.due) {
    return left.due - right.due;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function filterTasks(tasks, status, prioMin, dueMax) {
  const rows = [];
  for (const task of tasks) {
    if (status !== null && task.status !== status) {
      continue;
    }
    if (prioMin !== null && task.prio < prioMin) {
      continue;
    }
    if (dueMax !== null && task.due > dueMax) {
      continue;
    }
    rows.push(task);
  }
  rows.sort(compareTasks);
  return rows;
}

function leaderboard(tasks, k) {
  return tasks.slice().sort(compareTasks).slice(0, k);
}

function lateTasks(tasks, tick) {
  return tasks.filter((task) => isLate(task, tick));
}

module.exports = { compareTasks, filterTasks, leaderboard, lateTasks };
