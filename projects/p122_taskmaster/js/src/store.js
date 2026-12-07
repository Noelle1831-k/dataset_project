"use strict";

const MAX_TASKS = 200;

class Task {
  constructor(tid, name, priority, duration, deadline) {
    this.tid = tid;
    this.name = name;
    this.priority = priority;
    this.duration = duration;
    this.deadline = deadline;
    this.status = 0;
    this.start = 0;
    this.finish = 0;
  }

  clone() {
    const copy = new Task(this.tid, this.name, this.priority, this.duration, this.deadline);
    copy.status = this.status;
    copy.start = this.start;
    copy.finish = this.finish;
    return copy;
  }
}

class Store {
  constructor() {
    this.tasks = [];
    this.byId = new Map();
  }

  size() {
    return this.tasks.length;
  }

  find(tid) {
    return this.byId.get(tid);
  }

  add(task) {
    if (this.tasks.length >= MAX_TASKS || this.byId.has(task.tid)) {
      return false;
    }
    this.tasks.push(task);
    this.byId.set(task.tid, task);
    return true;
  }

  remove(tid) {
    const task = this.byId.get(tid);
    if (task === undefined) {
      return false;
    }
    this.byId.delete(tid);
    const index = this.tasks.indexOf(task);
    if (index >= 0) {
      this.tasks.splice(index, 1);
    }
    return true;
  }

  rebuild() {
    this.byId = new Map();
    for (const task of this.tasks) {
      this.byId.set(task.tid, task);
    }
  }

  snapshot() {
    return this.tasks.map((task) => task.clone());
  }

  restore(snapshot) {
    this.tasks = snapshot.map((task) => task.clone());
    this.rebuild();
  }
}

module.exports = { Task, Store, MAX_TASKS };
