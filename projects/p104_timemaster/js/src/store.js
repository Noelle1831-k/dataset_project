"use strict";

const MAX_TASKS = 64;
const MAX_HISTORY = 256;

function newStore() {
  return { tasks: new Map(), history: [], seq: 0 };
}

function taskCount(store) {
  return store.tasks.size;
}

function hasTask(store, taskId) {
  return store.tasks.has(taskId);
}

function getTask(store, taskId) {
  return store.tasks.get(taskId);
}

function makeTask(taskId, name, priority, duration, slot) {
  return { id: taskId, name: name, priority: priority, duration: duration, slot: slot };
}

function insertTask(store, task) {
  if (store.tasks.size >= MAX_TASKS) {
    return false;
  }
  store.tasks.set(task.id, task);
  store.seq += 1;
  return true;
}

function deleteTask(store, taskId) {
  if (!store.tasks.has(taskId)) {
    return null;
  }
  const removed = store.tasks.get(taskId);
  store.tasks.delete(taskId);
  store.seq += 1;
  return removed;
}

function taskIds(store) {
  const keys = Array.from(store.tasks.keys());
  keys.sort(function (left, right) {
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  });
  return keys;
}

function allTasks(store) {
  const ids = taskIds(store);
  const rows = [];
  for (let i = 0; i < ids.length; i += 1) {
    rows.push(store.tasks.get(ids[i]));
  }
  return rows;
}

module.exports = {
  MAX_TASKS,
  MAX_HISTORY,
  newStore,
  taskCount,
  hasTask,
  getTask,
  makeTask,
  insertTask,
  deleteTask,
  taskIds,
  allTasks,
};
