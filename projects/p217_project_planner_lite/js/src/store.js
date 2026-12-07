"use strict";

const MAX_TASKS = 128;
const OPEN = "OPEN";
const DONE = "DONE";
const OVERDUE = "OVERDUE";

class Task {
  constructor(tid, deadline, priority, effort, progress, doneDay) {
    this.tid = tid;
    this.deadline = deadline;
    this.priority = priority;
    this.effort = effort;
    this.progress = progress === undefined ? 0 : progress;
    this.doneDay = doneDay === undefined ? -1 : doneDay;
  }

  clone() {
    return new Task(this.tid, this.deadline, this.priority, this.effort,
      this.progress, this.doneDay);
  }

  status(today) {
    if (this.doneDay >= 0) {
      return DONE;
    }
    if (this.deadline < today) {
      return OVERDUE;
    }
    return OPEN;
  }
}

class Store {
  constructor() {
    this.today = 0;
    this.tasks = new Map();
  }

  reset(today) {
    this.today = today;
    this.tasks = new Map();
  }

  count() {
    return this.tasks.size;
  }

  get(tid) {
    return this.tasks.get(tid);
  }

  insert(task) {
    if (this.tasks.size >= MAX_TASKS) {
      return false;
    }
    this.tasks.set(task.tid, task);
    return true;
  }

  remove(tid) {
    if (!this.tasks.has(tid)) {
      return false;
    }
    this.tasks.delete(tid);
    return true;
  }

  ordered() {
    return Array.from(this.tasks.values()).sort((a, b) => a.tid - b.tid);
  }

  snapshot() {
    const copy = new Map();
    for (const [tid, task] of this.tasks) {
      copy.set(tid, task.clone());
    }
    return { today: this.today, tasks: copy };
  }

  restore(snap) {
    this.today = snap.today;
    this.tasks = new Map();
    for (const [tid, task] of snap.tasks) {
      this.tasks.set(tid, task.clone());
    }
  }
}

module.exports = { MAX_TASKS, OPEN, DONE, OVERDUE, Task, Store };
