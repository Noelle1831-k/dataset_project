"use strict";

const { taskRecord, restoreTask } = require("./domain");

function createRegistry() {
  const tasks = new Map();

  function exists(taskId) {
    return tasks.has(taskId);
  }

  function lookup(taskId) {
    return tasks.get(taskId);
  }

  function insert(task) {
    tasks.set(task.taskId, task);
  }

  function remove(taskId) {
    const found = tasks.get(taskId);
    tasks.delete(taskId);
    return found;
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function ownerTasks(owner) {
    return allTasks().filter((task) => task.owner === owner);
  }

  function owners() {
    return Array.from(new Set(allTasks().map((task) => task.owner))).sort();
  }

  function snapshot() {
    const saved = {};
    for (const [taskId, task] of tasks.entries()) {
      saved[taskId] = taskRecord(task);
    }
    return saved;
  }

  function restore(saved) {
    tasks.clear();
    for (const record of Object.values(saved)) {
      const task = restoreTask(record);
      tasks.set(task.taskId, task);
    }
  }

  function count() {
    return tasks.size;
  }

  return { exists, lookup, insert, remove, allTasks, ownerTasks, owners, snapshot, restore, count };
}

module.exports = { createRegistry };
