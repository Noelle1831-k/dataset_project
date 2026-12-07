"use strict";

function createRegistry() {
  const tasks = new Map();

  function contains(taskId) {
    return tasks.has(taskId);
  }

  function add(task) {
    if (tasks.has(task.taskId)) {
      return false;
    }
    tasks.set(task.taskId, task);
    return true;
  }

  return {
    contains,
    add,
    get(taskId) {
      return tasks.get(taskId);
    },
    replace(task) {
      if (!tasks.has(task.taskId)) {
        return false;
      }
      tasks.set(task.taskId, task);
      return true;
    },
    remove(taskId) {
      return tasks.delete(taskId);
    },
    all() {
      return Array.from(tasks.values());
    },
    count() {
      return tasks.size;
    },
    snapshot() {
      return Array.from(tasks.values()).map((task) => ({ ...task }));
    },
    restore(snapshot) {
      tasks.clear();
      snapshot.forEach((task) => tasks.set(task.taskId, { ...task }));
      return tasks.size;
    }
  };
}

module.exports = { createRegistry };
