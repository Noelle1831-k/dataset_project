"use strict";

const { createTask, toPlain } = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    has(id) { return items.has(id); },
    get(id) { return items.get(id); },
    add(task) { items.set(task.id, task); },
    replace(task) { items.set(task.id, task); },
    remove(id) { const old = items.get(id); items.delete(id); return old; },
    allTasks() { return Array.from(items.values()).sort((a, b) => a.id - b.id); },
    activeTasks() { return this.allTasks().filter((task) => task.status === "ACTIVE"); },
    counts() {
      const tasks = this.allTasks();
      const active = tasks.filter((task) => task.status === "ACTIVE").length;
      return [tasks.length, active, tasks.length - active];
    },
    occupiedMinutes() {
      return this.activeTasks().reduce((total, task) => total + task.duration, 0);
    },
    snapshot() { return this.allTasks().map(toPlain); },
    restore(snapshot) {
      items.clear();
      for (const data of snapshot) items.set(data.id, createTask(data));
    },
    size() { return items.size; },
  };
}

module.exports = { createRegistry };
