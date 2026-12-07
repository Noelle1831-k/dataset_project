"use strict";

const MAX_TASKS = 2000;
const STATUS_OPEN = "OPEN";
const STATUS_ACTIVE = "ACTIVE";
const STATUS_DONE = "DONE";

function makeTask(taskId, title, assignee, priority, deadline, effort) {
  return {
    id: taskId,
    title: title,
    assignee: assignee,
    priority: priority,
    deadline: deadline,
    effort: effort,
    progress: 0,
  };
}

function newStore() {
  return { tasks: [], history: [], dropped: 0 };
}

function statusOf(task) {
  if (task.progress >= 100) {
    return STATUS_DONE;
  }
  if (task.progress <= 0) {
    return STATUS_OPEN;
  }
  return STATUS_ACTIVE;
}

function findIndex(state, taskId) {
  const tasks = state.tasks;
  for (let index = 0; index < tasks.length; index += 1) {
    if (tasks[index].id === taskId) {
      return index;
    }
    if (tasks[index].id > taskId) {
      return -1;
    }
  }
  return -1;
}

function findTask(state, taskId) {
  const index = findIndex(state, taskId);
  if (index < 0) {
    return null;
  }
  return state.tasks[index];
}

function insertTask(state, task) {
  const tasks = state.tasks;
  let index = tasks.length;
  while (index > 0 && tasks[index - 1].id > task.id) {
    index -= 1;
  }
  tasks.splice(index, 0, task);
  return index;
}

function removeAt(state, index) {
  return state.tasks.splice(index, 1)[0];
}

function countTasks(state) {
  return state.tasks.length;
}

function snapshot(task) {
  return Object.assign({}, task);
}

function restore(state, task) {
  return insertTask(state, Object.assign({}, task));
}

module.exports = {
  MAX_TASKS,
  STATUS_OPEN,
  STATUS_ACTIVE,
  STATUS_DONE,
  makeTask,
  newStore,
  statusOf,
  findIndex,
  findTask,
  insertTask,
  removeAt,
  countTasks,
  snapshot,
  restore,
};
