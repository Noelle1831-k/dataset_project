"use strict";

const { cloneTask, taskConflicts } = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    add(task) {
      if (items.has(task.taskId)) throw new Error("DUPLICATE");
      items.set(task.taskId, task);
    },
    get(taskId) {
      return items.get(taskId);
    },
    put(task) {
      items.set(task.taskId, task);
    },
    remove(taskId) {
      const task = items.get(taskId);
      if (task === undefined) return undefined;
      items.delete(taskId);
      return task;
    },
    allTasks() {
      return Array.from(items.values());
    },
    count() {
      return items.size;
    },
    snapshot() {
      const copy = new Map();
      for (const [key, task] of items) copy.set(key, cloneTask(task));
      return copy;
    },
    restore(snapshot) {
      items.clear();
      for (const [key, task] of snapshot) items.set(key, cloneTask(task));
    },
    hasConflict(task) {
      if (task.start < 0 || task.start + task.duration > 1440) return true;
      for (const other of items.values()) {
        if (other.taskId !== task.taskId && taskConflicts(task, other)) return true;
      }
      return false;
    },
    scheduledCount() {
      let total = 0;
      for (const task of items.values()) if (task.start >= 0) total += 1;
      return total;
    },
    scheduledMinutes() {
      let total = 0;
      for (const task of items.values()) if (task.start >= 0) total += task.duration;
      return total;
    },
  };
}

module.exports = { createRegistry };
