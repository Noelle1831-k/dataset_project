"use strict";

const { cloneTask, rankCompare } = require("./domain");

function createRegistry() {
  let items = new Map();

  function insert(task) {
    items.set(task.id, task);
    return task;
  }

  function get(id) {
    return items.get(id);
  }

  function has(id) {
    return items.has(id);
  }

  function remove(id) {
    const task = items.get(id);
    items.delete(id);
    return task;
  }

  function count() {
    return items.size;
  }

  function all() {
    const keys = Array.from(items.keys()).sort();
    return keys.map((key) => items.get(key));
  }

  function ranked() {
    return all().sort(rankCompare);
  }

  function exportState() {
    const snapshot = new Map();
    items.forEach((task, id) => {
      snapshot.set(id, cloneTask(task));
    });
    return snapshot;
  }

  function loadState(snapshot) {
    items = new Map();
    snapshot.forEach((task, id) => {
      items.set(id, cloneTask(task));
    });
  }

  function totals() {
    if (items.size === 0) {
      return { planned: 0, span: 0 };
    }
    let planned = 0;
    let first = null;
    let last = null;
    items.forEach((task) => {
      planned += task.dur;
      if (first === null || task.start < first) {
        first = task.start;
      }
      if (last === null || task.start + task.dur > last) {
        last = task.start + task.dur;
      }
    });
    return { planned, span: last - first };
  }

  return { insert, get, has, remove, count, all, ranked, exportState, loadState, totals };
}

module.exports = { createRegistry };
