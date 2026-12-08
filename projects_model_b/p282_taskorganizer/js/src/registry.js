"use strict";
// Indexed repository, conflict scan and aggregate counters.
const { DomainError, overlaps } = require("./domain");

function createRegistry() {
  const tasks = {};
  return {
    tasks,
    add(task) {
      if (Object.prototype.hasOwnProperty.call(tasks, task.taskId)) throw new DomainError("DUP");
      tasks[task.taskId] = task;
    },
    get(taskId) {
      const task = tasks[taskId];
      if (!task) throw new DomainError("NOT_FOUND");
      return task;
    },
    remove(taskId) {
      const task = this.get(taskId);
      delete tasks[taskId];
      return task;
    },
    findConflict(candidate, exclude = null) {
      for (const task of Object.values(tasks)) {
        if (task.taskId === exclude || task.done === 1 || candidate.done === 1) continue;
        if (overlaps(task, candidate)) return task;
      }
      return null;
    },
    clone() {
      const copy = createRegistry();
      for (const task of Object.values(tasks)) {
        copy.tasks[task.taskId] = { ...task };
      }
      return copy;
    },
    counters() {
      let total = 0;
      let pending = 0;
      let done = 0;
      for (const task of Object.values(tasks)) {
        total += 1;
        if (task.done) done += 1;
        else pending += 1;
      }
      return { total, pending, done };
    }
  };
}

module.exports = { createRegistry };
