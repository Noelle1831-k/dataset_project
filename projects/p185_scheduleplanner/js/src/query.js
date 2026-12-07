"use strict";

const store = require("./store");

function statusName(code) {
  if (code === store.STATUS_PLANNED) {
    return "planned";
  }
  if (code === store.STATUS_DONE) {
    return "done";
  }
  return "pending";
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function formatTask(task) {
  return [
    task.id,
    statusName(task.status),
    String(task.dur),
    String(task.prio),
    String(task.deadline),
    String(task.start),
    String(task.end),
  ].join(" ");
}

function countStatus(state, code) {
  let total = 0;
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (state.tasks[i].status === code) {
      total += 1;
    }
  }
  return total;
}

function tasksWithStatus(state, code) {
  const picked = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    const task = state.tasks[i];
    if (task.status === code) {
      picked.push(task);
    }
  }
  return picked;
}

function collectSorted(state) {
  const copies = store.snapshot(state);
  copies.sort(function byId(left, right) {
    return compareIds(left.id, right.id);
  });
  return copies;
}

function listTasks(state) {
  const tasks = collectSorted(state);
  const lines = ["LIST " + String(tasks.length)];
  for (let i = 0; i < tasks.length; i += 1) {
    lines.push(formatTask(tasks[i]));
  }
  return lines;
}

function plannedIntervals(state) {
  const spans = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    const task = state.tasks[i];
    if (task.status === store.STATUS_PLANNED) {
      spans.push([task.start, task.end]);
    }
  }
  return spans;
}

function findByIdPrefix(state, prefix) {
  const hits = [];
  for (let i = 0; i < state.tasks.length; i += 1) {
    const id = state.tasks[i].id;
    if (id.slice(0, prefix.length) === prefix) {
      hits.push(id);
    }
  }
  hits.sort(compareIds);
  return hits;
}

module.exports = {
  statusName,
  compareIds,
  formatTask,
  countStatus,
  tasksWithStatus,
  collectSorted,
  listTasks,
  plannedIntervals,
  findByIdPrefix,
};
