"use strict";

class Task {
  constructor(taskId, title, priority, duration, deadline, progress) {
    this.taskId = taskId;
    this.title = title;
    this.priority = priority;
    this.duration = duration;
    this.deadline = deadline;
    this.progress = progress;
  }

  clone() {
    return new Task(this.taskId, this.title, this.priority,
      this.duration, this.deadline, this.progress);
  }

  status() {
    if (this.progress <= 0) {
      return "PENDING";
    }
    if (this.progress >= 100) {
      return "DONE";
    }
    return "ACTIVE";
  }
}

class Store {
  constructor() {
    this.tasks = new Map();
  }

  get(taskId) {
    return this.tasks.get(taskId);
  }

  exists(taskId) {
    return this.tasks.has(taskId);
  }

  insert(task) {
    this.tasks.set(task.taskId, task);
  }

  remove(taskId) {
    if (this.tasks.has(taskId)) {
      const old = this.tasks.get(taskId);
      this.tasks.delete(taskId);
      return old;
    }
    return undefined;
  }

  ordered() {
    const keys = [];
    for (const key of this.tasks.keys()) {
      keys.push(key);
    }
    keys.sort();
    const result = [];
    for (const key of keys) {
      result.push(this.tasks.get(key));
    }
    return result;
  }

  count() {
    return this.tasks.size;
  }
}

module.exports = { Task, Store };
