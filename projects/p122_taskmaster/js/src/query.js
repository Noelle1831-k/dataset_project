"use strict";

const ranking = require("./ranking");

function matches(task, mode) {
  if (mode === "ALL") {
    return true;
  }
  if (mode === "PENDING") {
    return task.status === 0;
  }
  if (mode === "SCHEDULED") {
    return task.status === 1;
  }
  if (mode === "DONE") {
    return task.status === 2;
  }
  if (mode === "URGENT") {
    return task.status !== 2 && ranking.pressure(task) <= 100;
  }
  return false;
}

function filterTasks(tasks, mode) {
  const result = [];
  for (const task of tasks) {
    if (matches(task, mode)) {
      result.push(task);
    }
  }
  return result;
}

function listTasks(store, mode, limit) {
  return ranking.topTasks(filterTasks(store.tasks, mode), limit);
}

function countStatus(tasks, status) {
  let count = 0;
  for (const task of tasks) {
    if (task.status === status) {
      count += 1;
    }
  }
  return count;
}

module.exports = { matches, filterTasks, listTasks, countStatus };
