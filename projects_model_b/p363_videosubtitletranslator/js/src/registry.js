'use strict';

function createRegistry() {
  const items = new Map();
  let added = 0;
  let removed = 0;

  function add(project) {
    if (items.has(project.pid)) return false;
    items.set(project.pid, project);
    added += 1;
    return true;
  }

  function get(pid) {
    return items.get(pid);
  }

  function remove(pid) {
    if (!items.has(pid)) return false;
    items.delete(pid);
    removed += 1;
    return true;
  }

  function count() {
    return items.size;
  }

  function idsSorted() {
    return Array.from(items.keys()).sort();
  }

  function allSorted() {
    return idsSorted().map((pid) => items.get(pid));
  }

  function totals() {
    let count = 0;
    let cues = 0;
    let chars = 0;
    let cost = 0;
    for (const pid of idsSorted()) {
      const project = items.get(pid);
      count += 1;
      cues += project.cues;
      chars += project.chars;
      cost += project.cost;
    }
    return { count, cues, chars, cost };
  }

  function countStatus(status) {
    let total = 0;
    for (const project of items.values()) {
      if (project.status === status) total += 1;
    }
    return total;
  }

  return { add, get, remove, count, idsSorted, allSorted, totals, countStatus,
    stats: () => ({ added, removed }) };
}

module.exports = { createRegistry };
