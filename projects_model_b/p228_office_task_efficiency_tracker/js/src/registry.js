"use strict";

const { CATEGORIES, STATUS_OPEN, createTask, restoreTask } = require("./domain");

const CAPACITY = 4096;

function createRegistry() {
  const items = new Map();
  const stats = { inserted: 0, removed: 0, completed: 0 };

  function isFull() {
    return items.size >= CAPACITY;
  }

  function has(tid) {
    return items.has(tid);
  }

  function get(tid) {
    return items.has(tid) ? items.get(tid) : null;
  }

  function add(task) {
    if (isFull() || items.has(task.tid)) return false;
    items.set(task.tid, task);
    stats.inserted += 1;
    return true;
  }

  function remove(tid) {
    if (!items.has(tid)) return null;
    const task = items.get(tid);
    items.delete(tid);
    stats.removed += 1;
    return task;
  }

  function restore(tid, state) {
    if (items.has(tid)) {
      return restoreTask(items.get(tid), state);
    }
    const task = createTask(state.tid, state.cat, state.est, state.due);
    restoreTask(task, state);
    items.set(tid, task);
    stats.inserted += 1;
    return task;
  }

  function all() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function categoryCounts() {
    const counts = {};
    for (const name of CATEGORIES) counts[name] = 0;
    for (const task of items.values()) counts[task.cat] += 1;
    return counts;
  }

  function openCount() {
    let total = 0;
    for (const task of items.values()) {
      if (task.status === STATUS_OPEN) total += 1;
    }
    return total;
  }

  return { isFull, has, get, add, remove, restore, all, count, categoryCounts, openCount, stats };
}

module.exports = { CAPACITY, createRegistry };
