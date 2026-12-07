"use strict";

function createRegistry() {
  let tasks = new Map();
  let version = 0;

  function contains(taskId) {
    return tasks.has(taskId);
  }

  function get(taskId) {
    return tasks.get(taskId) || null;
  }

  function insert(task) {
    tasks.set(task.taskId, task);
  }

  function replace(task) {
    tasks.set(task.taskId, task);
  }

  function remove(taskId) {
    const found = tasks.get(taskId) || null;
    tasks.delete(taskId);
    return found;
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function count() {
    return tasks.size;
  }

  function snapshot() {
    return { version, tasks: new Map(tasks) };
  }

  function restore(saved) {
    version = saved.version;
    tasks = new Map(saved.tasks);
  }

  function advance() {
    version += 1;
    return version;
  }

  return { contains, get, insert, replace, remove, allTasks, count, snapshot, restore, advance };
}

module.exports = { createRegistry };
