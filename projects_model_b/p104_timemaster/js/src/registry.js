"use strict";

function createRegistry() {
  const tasks = new Map();
  const order = [];

  function has(tid) {
    return tasks.has(tid);
  }

  function get(tid) {
    return tasks.get(tid);
  }

  function insert(task) {
    tasks.set(task.tid, task);
    order.push(task.tid);
  }

  function replace(task) {
    if (!tasks.has(task.tid)) {
      order.push(task.tid);
    }
    tasks.set(task.tid, task);
  }

  function remove(tid) {
    if (!tasks.has(tid)) {
      return false;
    }
    tasks.delete(tid);
    const index = order.indexOf(tid);
    if (index >= 0) {
      order.splice(index, 1);
    }
    return true;
  }

  function all() {
    const output = [];
    for (const tid of order) {
      const task = tasks.get(tid);
      if (task !== undefined) {
        output.push(task);
      }
    }
    return output;
  }

  function dayTasks(day) {
    return all().filter((task) => task.day === day);
  }

  function days() {
    const seen = new Set();
    for (const task of tasks.values()) {
      seen.add(task.day);
    }
    return Array.from(seen).sort((a, b) => a - b);
  }

  function stateCounts() {
    const counts = { pending: 0, done: 0, skipped: 0 };
    for (const task of tasks.values()) {
      counts[task.state] += 1;
    }
    return counts;
  }

  function dayLoad(day) {
    let total = 0;
    for (const task of tasks.values()) {
      if (task.day === day && task.state !== "skipped") {
        total += task.dur;
      }
    }
    return total;
  }

  return {
    has,
    get,
    insert,
    replace,
    remove,
    all,
    dayTasks,
    days,
    stateCounts,
    dayLoad,
    size: () => tasks.size,
  };
}

module.exports = { createRegistry };
