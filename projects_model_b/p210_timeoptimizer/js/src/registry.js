"use strict";

const { DomainError, ERR, MAX_TASKS } = require("./domain");

function createRegistry() {
  const tasks = new Map();

  function get(ident) {
    return tasks.get(ident);
  }

  function requireTask(ident) {
    const task = get(ident);
    if (task === undefined) throw new DomainError(ERR.NOT_FOUND);
    return task;
  }

  function insert(task) {
    if (tasks.has(task.ident)) throw new DomainError(ERR.CONFLICT);
    if (tasks.size >= MAX_TASKS) throw new DomainError(ERR.LIMIT);
    tasks.set(task.ident, task);
  }

  function replace(task) {
    if (!tasks.has(task.ident)) throw new DomainError(ERR.NOT_FOUND);
    tasks.set(task.ident, task);
  }

  function remove(ident) {
    const task = requireTask(ident);
    tasks.delete(ident);
    let detached = 0;
    for (const other of tasks.values()) {
      if (other.deps.includes(ident)) {
        other.deps = other.deps.filter((dep) => dep !== ident);
        detached += 1;
      }
    }
    return { task, detached };
  }

  function allTasks() {
    return Array.from(tasks.values());
  }

  function missingDeps(deps) {
    return deps.filter((dep) => !tasks.has(dep));
  }

  return { get, require: requireTask, insert, replace, remove, allTasks, missingDeps };
}

function createsCycle(tasks, ident, deps) {
  const graph = new Map(tasks.map((task) => [task.ident, task.deps]));
  graph.set(ident, deps.slice());
  const stack = deps.slice();
  const seen = new Set();
  while (stack.length > 0) {
    const node = stack.pop();
    if (node === ident) return true;
    if (seen.has(node)) continue;
    seen.add(node);
    const next = graph.get(node);
    if (next !== undefined) stack.push(...next);
  }
  return false;
}

function restoreRegistry(registry, tasks) {
  for (const ident of registry.allTasks().map((task) => task.ident)) {
    registry.remove(ident);
  }
  for (const task of tasks) registry.insert(task);
}

module.exports = { createRegistry, createsCycle, restoreRegistry };
