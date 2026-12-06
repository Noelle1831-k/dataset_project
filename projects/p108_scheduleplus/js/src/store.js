"use strict";

class TaskStore {
  constructor() {
    this.tasks = new Map();
    this.seq = 0;
  }

  cloneTask(task) {
    return {
      id: task.id,
      title: task.title,
      priority: task.priority,
      start: task.start,
      duration: task.duration,
    };
  }

  clear() {
    this.tasks.clear();
    this.seq = 0;
  }

  size() {
    return this.tasks.size;
  }

  has(tid) {
    return this.tasks.has(tid);
  }

  get(tid) {
    return this.tasks.get(tid);
  }

  put(task) {
    this.tasks.set(task.id, task);
    this.seq += 1;
    return task;
  }

  remove(tid) {
    if (!this.tasks.has(tid)) {
      return false;
    }
    this.tasks.delete(tid);
    this.seq += 1;
    return true;
  }

  allTasks() {
    const out = [];
    for (const task of this.tasks.values()) {
      out.push(task);
    }
    return out;
  }

  snapshot() {
    const out = new Map();
    for (const [tid, task] of this.tasks.entries()) {
      out.set(tid, this.cloneTask(task));
    }
    return out;
  }

  restore(snap) {
    this.tasks = new Map();
    for (const [tid, task] of snap.entries()) {
      this.tasks.set(tid, this.cloneTask(task));
    }
    this.seq += 1;
  }
}

function endOf(task) {
  return task.start + task.duration;
}

module.exports = { TaskStore, endOf };
