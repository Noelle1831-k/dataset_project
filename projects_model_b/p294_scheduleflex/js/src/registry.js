"use strict";

const { STATUS, LIMITS, taskFromRecord } = require("./domain");

function createRegistry() {
  const tasks = new Map();
  let windowBegin = 0;
  let windowEnd = LIMITS.horizonEnd;

  function add(task) {
    tasks.set(task.id, task);
  }

  function get(taskId) {
    return tasks.get(taskId);
  }

  function contains(taskId) {
    return tasks.has(taskId);
  }

  function remove(taskId) {
    const found = tasks.get(taskId);
    tasks.delete(taskId);
    return found;
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function replace(task) {
    tasks.set(task.id, task);
  }

  function reservations(excludeId = null) {
    const result = [];
    for (const task of tasks.values()) {
      if (task.status === STATUS.SCHEDULED && task.id !== excludeId) {
        result.push([task.start, task.dur]);
      }
    }
    return result;
  }

  function snapshot() {
    return {
      window: [windowBegin, windowEnd],
      tasks: Array.from(tasks.values(), (task) => task.toRecord()),
    };
  }

  function restore(state) {
    [windowBegin, windowEnd] = state.window;
    tasks.clear();
    for (const record of state.tasks) {
      const task = taskFromRecord(record);
      tasks.set(task.id, task);
    }
  }

  function counts() {
    let scheduled = 0;
    for (const task of tasks.values()) {
      if (task.scheduled) {
        scheduled += 1;
      }
    }
    return { total: tasks.size, scheduled };
  }

  return {
    add, get, contains, remove, allTasks, replace, reservations,
    snapshot, restore, counts,
    get windowBegin() { return windowBegin; },
    get windowEnd() { return windowEnd; },
    setWindow(begin, end) {
      windowBegin = begin;
      windowEnd = end;
    },
  };
}

module.exports = { createRegistry };
