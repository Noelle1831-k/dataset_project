"use strict";

const { DomainError, ERR, buildTask, applyUpdate } = require("./domain");
const { decodeId } = require("./lexer");
const { createRegistry, createsCycle, restoreRegistry } = require("./registry");
const { planPending, filterTasks } = require("./search");
const metrics = require("./metrics");

function createEngine(registry = createRegistry()) {
  function checkRefs(deps) {
    if (registry.missingDeps(deps).length > 0) throw new DomainError(ERR.NOT_FOUND);
  }

  function add(values) {
    const task = buildTask(values);
    checkRefs(task.deps);
    if (createsCycle(registry.allTasks(), task.ident, task.deps)) {
      throw new DomainError(ERR.CYCLE);
    }
    registry.insert(task);
    return task;
  }

  function update(values) {
    const ident = decodeId(values.id);
    if (ident === null) throw new DomainError(ERR.ARG);
    const current = registry.require(ident);
    const candidate = applyUpdate(current, values);
    checkRefs(candidate.deps);
    if (createsCycle(registry.allTasks(), ident, candidate.deps)) {
      throw new DomainError(ERR.CYCLE);
    }
    registry.replace(candidate);
    return candidate;
  }

  function remove(values) {
    const keys = Object.keys(values);
    if (keys.length !== 1 || keys[0] !== "id") throw new DomainError(ERR.ARG);
    const ident = decodeId(values.id);
    if (ident === null) throw new DomainError(ERR.ARG);
    return registry.remove(ident);
  }

  function schedule() {
    return planPending(registry.allTasks());
  }

  function filter(values) {
    return filterTasks(registry.allTasks(), values).map((task) => task.ident);
  }

  function report(version) {
    return metrics.reportLine(registry.allTasks(), schedule(), version);
  }

  function rollback(target, journal) {
    const tasks = journal.restore(target);
    restoreRegistry(registry, tasks);
    return journal.record(registry.allTasks());
  }

  return { registry, add, update, remove, schedule, filter, report, rollback };
}

module.exports = { createEngine };
