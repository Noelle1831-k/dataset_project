"use strict";

const domain = require("./domain");

function createRegistry() {
  const tasks = new Map();
  let totalDur = 0;
  const priCounts = { 1: 0, 2: 0, 3: 0, 4: 0, 5: 0 };
  const tagCounts = new Map();

  function size() {
    return tasks.size;
  }

  function has(tid) {
    return tasks.has(tid);
  }

  function get(tid) {
    return tasks.get(tid);
  }

  function bumpTag(tag, delta) {
    const next = (tagCounts.get(tag) || 0) + delta;
    if (next <= 0) {
      tagCounts.delete(tag);
    } else {
      tagCounts.set(tag, next);
    }
  }

  function insert(task) {
    if (tasks.has(task.tid)) {
      return false;
    }
    tasks.set(task.tid, task);
    totalDur += task.dur;
    priCounts[task.pri] += 1;
    bumpTag(task.tag, 1);
    return true;
  }

  function replace(task) {
    const previous = tasks.get(task.tid);
    if (previous === undefined) {
      return false;
    }
    totalDur += task.dur - previous.dur;
    priCounts[previous.pri] -= 1;
    priCounts[task.pri] += 1;
    bumpTag(previous.tag, -1);
    bumpTag(task.tag, 1);
    tasks.set(task.tid, task);
    return true;
  }

  function remove(tid) {
    const previous = tasks.get(tid);
    if (previous === undefined) {
      return null;
    }
    tasks.delete(tid);
    totalDur -= previous.dur;
    priCounts[previous.pri] -= 1;
    bumpTag(previous.tag, -1);
    return previous;
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function snapshot() {
    return allTasks().map((task) => domain.cloneTask(task));
  }

  function restore(records) {
    tasks.clear();
    totalDur = 0;
    for (const key of Object.keys(priCounts)) {
      priCounts[key] = 0;
    }
    tagCounts.clear();
    for (const task of records) {
      insert(domain.cloneTask(task));
    }
    return tasks.size;
  }

  return {
    size,
    has,
    get,
    insert,
    replace,
    remove,
    allTasks,
    snapshot,
    restore,
    totalDuration: () => totalDur,
    priCounts: () => Object.assign({}, priCounts),
    tagCounts: () => Object.fromEntries(tagCounts),
  };
}

module.exports = { createRegistry };
