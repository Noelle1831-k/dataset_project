"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(project) {
    items.set(project.pid, project);
  }

  function get(pid) {
    return items.has(pid) ? items.get(pid) : undefined;
  }

  function remove(pid) {
    const found = get(pid);
    items.delete(pid);
    return found;
  }

  function contains(pid) {
    return items.has(pid);
  }

  function size() {
    return items.size;
  }

  function allProjects() {
    const ids = Array.from(items.keys()).sort(compareIds);
    return ids.map((pid) => items.get(pid));
  }

  function cloneState() {
    return allProjects().map((project) => domain.cloneProject(project));
  }

  function restore(state) {
    items.clear();
    for (const project of state) {
      items.set(project.pid, domain.cloneProject(project));
    }
  }

  function statusCounts() {
    const counts = { OPEN: 0, HOLD: 0, DONE: 0 };
    for (const project of items.values()) {
      if (Object.prototype.hasOwnProperty.call(counts, project.status)) {
        counts[project.status] += 1;
      }
    }
    return counts;
  }

  return { add, get, remove, contains, size, allProjects, cloneState, restore,
    statusCounts };
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = { createRegistry, compareIds };
