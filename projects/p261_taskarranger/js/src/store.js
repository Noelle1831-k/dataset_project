"use strict";

class Task {
  constructor(taskId, title, category, priority, duration, start) {
    this.taskId = taskId;
    this.title = title;
    this.category = category;
    this.priority = priority;
    this.duration = duration;
    this.start = start;
  }

  toTuple() {
    return [this.taskId, this.title, this.category,
      this.priority, this.duration, this.start];
  }

  render() {
    return "T " + this.taskId + " " + this.category + " " + this.priority +
      " " + this.duration + " " + this.start;
  }
}

function taskFromTuple(row) {
  return new Task(row[0], row[1], row[2], row[3], row[4], row[5]);
}

class Store {
  constructor() {
    this.tasks = new Map();
    this.ids = [];
  }

  size() {
    return this.ids.length;
  }

  find(taskId) {
    const task = this.tasks.get(taskId);
    if (task === undefined) {
      return null;
    }
    return task;
  }

  add(task) {
    if (!this.tasks.has(task.taskId)) {
      this.ids.push(task.taskId);
    }
    this.tasks.set(task.taskId, task);
  }

  remove(taskId) {
    this.tasks.delete(taskId);
    const at = this.ids.indexOf(taskId);
    if (at >= 0) {
      this.ids.splice(at, 1);
    }
  }

  ordered() {
    const rows = [];
    for (let i = 0; i < this.ids.length; i += 1) {
      rows.push(this.tasks.get(this.ids[i]));
    }
    return rows;
  }

  scheduled() {
    return this.ordered().filter((task) => task.start >= 0);
  }

  snapshot() {
    return this.ordered().map((task) => task.toTuple());
  }

  restore(state) {
    this.tasks = new Map();
    this.ids = [];
    for (let i = 0; i < state.length; i += 1) {
      this.add(taskFromTuple(state[i]));
    }
  }

  overlaps(start, duration, skipId) {
    const rows = this.ordered();
    for (let i = 0; i < rows.length; i += 1) {
      const task = rows[i];
      if (task.taskId === skipId || task.start < 0) {
        continue;
      }
      if (start < task.start + task.duration && task.start < start + duration) {
        return true;
      }
    }
    return false;
  }
}

module.exports = { Task, Store, taskFromTuple };
