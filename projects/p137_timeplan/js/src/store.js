"use strict";

const { MAX_TASKS, MAX_HISTORY } = require("./parser");

class Task {
  constructor(taskId, deadline, duration, priority) {
    this.id = taskId;
    this.deadline = deadline;
    this.duration = duration;
    this.priority = priority;
    this.progress = 0;
    this.done = false;
  }

  status() {
    return this.done ? "DONE" : "OPEN";
  }

  snapshot() {
    return [this.id, this.deadline, this.duration, this.priority,
      this.progress, this.done];
  }
}

class Store {
  constructor() {
    this.tasks = [];
    this.actions = [];
    this.serial = 1;
  }

  find(taskId) {
    let low = 0;
    let high = this.tasks.length - 1;
    while (low <= high) {
      const middle = Math.floor((low + high) / 2);
      const current = this.tasks[middle];
      if (current.id === taskId) {
        return middle;
      }
      if (current.id < taskId) {
        low = middle + 1;
      } else {
        high = middle - 1;
      }
    }
    return -1;
  }

  insert(task) {
    if (this.tasks.length >= MAX_TASKS) {
      return false;
    }
    let position = 0;
    while (position < this.tasks.length && this.tasks[position].id < task.id) {
      position += 1;
    }
    this.tasks.splice(position, 0, task);
    return true;
  }

  eraseAt(index) {
    if (index < 0 || index >= this.tasks.length) {
      return null;
    }
    return this.tasks.splice(index, 1)[0];
  }

  restore(task) {
    const index = this.find(task.id);
    if (index >= 0) {
      this.tasks[index] = task;
      return true;
    }
    return this.insert(task);
  }

  pushAction(kind, task) {
    if (this.actions.length >= MAX_HISTORY) {
      this.actions.shift();
    }
    this.actions.push({ kind, snapshot: task.snapshot() });
    this.serial += 1;
  }

  popAction() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }
}

module.exports = { Task, Store };
