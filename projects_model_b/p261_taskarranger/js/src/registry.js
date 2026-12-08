"use strict";

const { cloneTask } = require("./domain");

function createRegistry() {
  let items = new Map();

  function add(task) {
    if (items.has(task.id)) {
      return false;
    }
    items.set(task.id, task);
    return true;
  }

  function get(taskId) {
    return items.get(taskId);
  }

  function remove(taskId) {
    const task = items.get(taskId);
    items.delete(taskId);
    return task;
  }

  function count() {
    return items.size;
  }

  function tasks() {
    return Array.from(items.values());
  }

  function snapshot() {
    const keys = Array.from(items.keys()).sort((left, right) => left - right);
    return keys.map((key) => cloneTask(items.get(key)));
  }

  function restore(snapshotValue) {
    items = new Map();
    for (const task of snapshotValue) {
      items.set(task.id, cloneTask(task));
    }
  }

  function counts() {
    let pending = 0;
    let planned = 0;
    for (const task of items.values()) {
      if (task.status === "PENDING") {
        pending += 1;
      } else {
        planned += 1;
      }
    }
    return { total: items.size, pending, planned };
  }

  function totalDuration() {
    let total = 0;
    for (const task of items.values()) {
      total += task.duration;
    }
    return total;
  }

  return { add, get, remove, count, tasks, snapshot, restore, counts, totalDuration };
}

module.exports = { createRegistry };
