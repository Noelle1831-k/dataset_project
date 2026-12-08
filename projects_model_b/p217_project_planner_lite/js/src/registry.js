"use strict";

const { STATUSES, MAX_TASKS, cloneTask } = require("./domain");

function createRegistry() {
  const items = new Map();

  function size() {
    return items.size;
  }

  function get(id) {
    return items.get(id);
  }

  function add(task) {
    if (items.size >= MAX_TASKS) {
      return false;
    }
    items.set(task.id, task);
    return true;
  }

  function remove(id) {
    const existed = items.has(id);
    items.delete(id);
    return existed;
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function tasks() {
    return ids().map((id) => items.get(id));
  }

  function counts() {
    const out = {};
    for (const status of STATUSES) {
      out[status] = 0;
    }
    for (const task of items.values()) {
      out[task.status] += 1;
    }
    return out;
  }

  function effort() {
    const out = {};
    for (const status of STATUSES) {
      out[status] = 0;
    }
    for (const task of items.values()) {
      out[task.status] += task.est;
    }
    return out;
  }

  function snapshot() {
    const snap = new Map();
    for (const [id, task] of items) {
      snap.set(id, cloneTask(task));
    }
    return snap;
  }

  function restore(snap) {
    items.clear();
    for (const [id, task] of snap) {
      items.set(id, cloneTask(task));
    }
  }

  return { size, get, add, remove, ids, tasks, counts, effort, snapshot, restore };
}

function summarize(registry) {
  return {
    total: registry.size(),
    counts: registry.counts(),
    effort: registry.effort(),
    tasks: registry.tasks(),
  };
}

module.exports = { createRegistry, summarize };
