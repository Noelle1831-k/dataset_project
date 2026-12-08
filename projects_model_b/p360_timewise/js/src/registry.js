"use strict";

const { OPEN, ACTIVE, DONE, taskStatus, snapshotTask, restoreTask } = require("./domain");

function createRegistry() {
  const tasks = new Map();

  function add(task) {
    if (tasks.has(task.id)) return false;
    tasks.set(task.id, task);
    return true;
  }

  function get(id) {
    return tasks.get(id);
  }

  function remove(id) {
    if (!tasks.has(id)) return false;
    tasks.delete(id);
    return true;
  }

  function all() {
    return Array.from(tasks.values());
  }

  function counts() {
    const result = { [OPEN]: 0, [ACTIVE]: 0, [DONE]: 0 };
    for (const task of tasks.values()) result[taskStatus(task)] += 1;
    return result;
  }

  function totals() {
    let estimate = 0;
    let spent = 0;
    for (const task of tasks.values()) {
      estimate += task.estimate;
      spent += task.spent;
    }
    return { estimate, spent };
  }

  function snapshot() {
    const image = {};
    for (const [id, task] of tasks.entries()) image[id] = snapshotTask(task);
    return image;
  }

  function restore(image) {
    tasks.clear();
    for (const id of Object.keys(image)) tasks.set(id, restoreTask(image[id]));
  }

  return { add, get, remove, all, counts, totals, snapshot, restore };
}

module.exports = { createRegistry };
