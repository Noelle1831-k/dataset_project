"use strict";

const { MAX_TASKS, decodeTask, encodeTask } = require("./domain");
const { LexError } = require("./lexer");

function createRegistry() {
  const tasks = new Map();
  let nextId = 1;

  return {
    tasks,
    size() {
      return tasks.size;
    },
    getNextId() {
      return nextId;
    },
    setNextId(value) {
      nextId = value;
    },
    insert(task) {
      if (tasks.has(task.taskId) || tasks.size >= MAX_TASKS) {
        throw new LexError("LIMIT");
      }
      tasks.set(task.taskId, task);
    },
    get(taskId) {
      const task = tasks.get(taskId);
      if (task === undefined) throw new LexError("NOT_FOUND");
      return task;
    },
    remove(taskId) {
      this.get(taskId);
      tasks.delete(taskId);
    },
    counts() {
      let total = 0;
      let done = 0;
      let duration = 0;
      for (const task of tasks.values()) {
        total += 1;
        duration += task.duration;
        if (task.status === "done") done += 1;
      }
      return { total, pending: total - done, done, duration };
    },
    encodeState() {
      const records = [];
      for (const task of tasks.values()) records.push(encodeTask(task));
      return [String(nextId), ...records].join("\n");
    },
    restoreState(blob) {
      const lines = blob.split("\n");
      tasks.clear();
      nextId = Number(lines[0]);
      for (let index = 1; index < lines.length; index += 1) {
        if (lines[index] === "") continue;
        const task = decodeTask(lines[index]);
        tasks.set(task.taskId, task);
      }
    },
  };
}

module.exports = { createRegistry };
