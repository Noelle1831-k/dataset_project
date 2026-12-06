"use strict";

const store = require("./store");

function priorityOrder(left, right) {
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function filterTasks(db, minPriority) {
  const picked = [];
  const tasks = store.allTasks(db);
  for (let i = 0; i < tasks.length; i += 1) {
    if (tasks[i].priority >= minPriority) {
      picked.push(tasks[i]);
    }
  }
  picked.sort(priorityOrder);
  return picked;
}

function scheduleOrder(left, right) {
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  if (left.slot !== right.slot) {
    return left.slot - right.slot;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function plan(db) {
  const ordered = store.allTasks(db);
  ordered.sort(scheduleOrder);
  const items = [];
  let cursor = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    const task = ordered[i];
    const start = cursor > task.slot ? cursor : task.slot;
    const end = start + task.duration;
    items.push({ id: task.id, start: start, end: end });
    cursor = end;
  }
  return { items: items, makespan: cursor };
}

function overlapping(left, right) {
  const leftEnd = left.slot + left.duration;
  const rightEnd = right.slot + right.duration;
  return left.slot < rightEnd && right.slot < leftEnd;
}

function overlapPairs(db) {
  const tasks = store.allTasks(db);
  let total = 0;
  let i = 0;
  while (i < tasks.length) {
    let j = i + 1;
    while (j < tasks.length) {
      if (overlapping(tasks[i], tasks[j])) {
        total += 1;
      }
      j += 1;
    }
    i += 1;
  }
  return total;
}

module.exports = { priorityOrder, filterTasks, scheduleOrder, plan, overlapping, overlapPairs };
