"use strict";

const { cloneTask, validAtom } = require("./domain");

function createRegistry() {
  const tasks = {};

  function add(task) {
    if (Object.prototype.hasOwnProperty.call(tasks, task.id)) {
      return false;
    }
    tasks[task.id] = cloneTask(task);
    return true;
  }

  function replace(task) {
    if (!Object.prototype.hasOwnProperty.call(tasks, task.id)) {
      return false;
    }
    tasks[task.id] = cloneTask(task);
    return true;
  }

  function get(id) {
    if (!Object.prototype.hasOwnProperty.call(tasks, id)) {
      return undefined;
    }
    return tasks[id];
  }

  function remove(id) {
    if (!Object.prototype.hasOwnProperty.call(tasks, id)) {
      return false;
    }
    delete tasks[id];
    return true;
  }

  function snapshot() {
    return Object.keys(tasks).sort().map((id) => cloneTask(tasks[id]));
  }

  function restore(state) {
    for (const id of Object.keys(tasks)) {
      delete tasks[id];
    }
    for (const task of state) {
      tasks[task.id] = cloneTask(task);
    }
  }

  function allTasks() {
    return Object.keys(tasks).sort().map((id) => cloneTask(tasks[id]));
  }

  function count() {
    return Object.keys(tasks).length;
  }

  return {
    tasks, add, replace, get, remove, snapshot, restore, allTasks, count,
    validIdent: (id) => validAtom(id, 16),
  };
}

module.exports = { createRegistry };
