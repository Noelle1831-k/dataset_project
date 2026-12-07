"use strict";

const {
  MAX_TASKS, cloneTask, restoreTask, isAlerting,
} = require("./domain");

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function has(taskId) {
    return items.has(taskId);
  }

  function get(taskId) {
    return items.get(taskId);
  }

  function add(task) {
    if (items.size >= MAX_TASKS || items.has(task.id)) {
      return false;
    }
    items.set(task.id, task);
    return true;
  }

  function remove(taskId) {
    if (!items.has(taskId)) {
      return false;
    }
    items.delete(taskId);
    return true;
  }

  function allTasks() {
    return Array.from(items.values());
  }

  function activeCount() {
    let total = 0;
    for (const task of items.values()) {
      if (task.running) {
        total += 1;
      }
    }
    return total;
  }

  function alertCount() {
    let total = 0;
    for (const task of items.values()) {
      if (isAlerting(task)) {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    return allTasks().map((task) => cloneTask(task));
  }

  function restore(records) {
    items.clear();
    for (const record of records) {
      const task = restoreTask(record);
      items.set(task.id, task);
    }
  }

  return {
    count,
    has,
    get,
    add,
    remove,
    allTasks,
    activeCount,
    alertCount,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
