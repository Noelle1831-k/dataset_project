"use strict";

const { cloneTask, scoreOf, STATUS_DONE } = require("./domain");

function createRegistry() {
  let tasks = new Map();

  function add(task) {
    if (tasks.has(task.id)) {
      return false;
    }
    tasks.set(task.id, task);
    return true;
  }

  function find(id) {
    return tasks.get(id);
  }

  function remove(id) {
    const task = tasks.get(id);
    if (task !== undefined) {
      tasks.delete(id);
    }
    return task;
  }

  function snapshot() {
    const copy = new Map();
    for (const [id, task] of tasks) {
      copy.set(id, cloneTask(task));
    }
    return copy;
  }

  function restore(saved) {
    const next = new Map();
    for (const [id, task] of saved) {
      next.set(id, cloneTask(task));
    }
    tasks = next;
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function size() {
    return tasks.size;
  }

  function doneCount() {
    let total = 0;
    for (const task of tasks.values()) {
      if (task.status === STATUS_DONE) total += 1;
    }
    return total;
  }

  function totalDuration() {
    let total = 0;
    for (const task of tasks.values()) total += task.duration;
    return total;
  }

  function totalScore() {
    let total = 0;
    for (const task of tasks.values()) total += scoreOf(task);
    return total;
  }

  return {
    add,
    find,
    remove,
    snapshot,
    restore,
    allTasks,
    size,
    doneCount,
    totalDuration,
    totalScore,
  };
}

module.exports = { createRegistry };
