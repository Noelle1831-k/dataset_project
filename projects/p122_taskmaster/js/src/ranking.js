"use strict";

function pressure(task) {
  const slack = task.deadline - task.duration;
  if (slack < 0) {
    return 0;
  }
  return slack;
}

function compareTasks(left, right) {
  if (left.priority !== right.priority) {
    return left.priority > right.priority ? -1 : 1;
  }
  if (left.deadline !== right.deadline) {
    return left.deadline < right.deadline ? -1 : 1;
  }
  if (left.duration !== right.duration) {
    return left.duration < right.duration ? -1 : 1;
  }
  if (left.tid !== right.tid) {
    return left.tid < right.tid ? -1 : 1;
  }
  return 0;
}

function sortTasks(tasks) {
  return tasks.slice().sort(compareTasks);
}

function topTasks(tasks, limit) {
  if (limit <= 0) {
    return [];
  }
  return sortTasks(tasks).slice(0, limit);
}

module.exports = { pressure, compareTasks, sortTasks, topTasks };
