"use strict";

function isPending(task) {
  return task.status === 0;
}

function isDone(task) {
  return task.status === 1;
}

function isScheduled(task) {
  return task.status === 0 && task.start >= 0;
}

function pendingTasks(state) {
  return state.tasks.filter(isPending);
}

function doneTasks(state) {
  return state.tasks.filter(isDone);
}

function compareSchedule(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function scheduleOrder(state) {
  return pendingTasks(state).sort(compareSchedule);
}

function countScheduled(state) {
  let total = 0;
  for (let index = 0; index < state.tasks.length; index += 1) {
    if (isScheduled(state.tasks[index])) {
      total += 1;
    }
  }
  return total;
}

function byIdOrder(state) {
  return state.tasks.slice().sort(function compareId(a, b) {
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
}

module.exports = {
  isPending: isPending,
  isDone: isDone,
  isScheduled: isScheduled,
  pendingTasks: pendingTasks,
  doneTasks: doneTasks,
  compareSchedule: compareSchedule,
  scheduleOrder: scheduleOrder,
  countScheduled: countScheduled,
  byIdOrder: byIdOrder,
};
