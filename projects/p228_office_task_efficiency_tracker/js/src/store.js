"use strict";

const STATUS_OPEN = "OPEN";
const STATUS_ACTIVE = "ACTIVE";
const STATUS_DONE = "DONE";
const MAX_TASKS = 512;
const NO_DAY = -1;

class Task {
  constructor(tid, name, category, deadline, estimate) {
    this.tid = tid;
    this.name = name;
    this.category = category;
    this.deadline = deadline;
    this.estimate = estimate;
    this.spent = 0;
    this.status = STATUS_OPEN;
    this.doneDay = NO_DAY;
  }

  isFinished() {
    return this.status === STATUS_DONE;
  }

  isOverdue() {
    return this.status === STATUS_DONE && this.doneDay > this.deadline;
  }

  toRow() {
    return [this.tid, this.name, this.category, this.deadline,
      this.estimate, this.spent, this.status, this.doneDay];
  }

  static fromRow(row) {
    const task = new Task(row[0], row[1], row[2], row[3], row[4]);
    task.spent = row[5];
    task.status = row[6];
    task.doneDay = row[7];
    return task;
  }
}

class Store {
  constructor() {
    this.tasks = [];
    this.index = {};
  }

  size() {
    return this.tasks.length;
  }

  has(tid) {
    return Object.prototype.hasOwnProperty.call(this.index, tid);
  }

  find(tid) {
    if (!this.has(tid)) {
      return null;
    }
    const pos = this.index[tid];
    if (pos >= this.tasks.length) {
      throw new Error("stale index entry");
    }
    return this.tasks[pos];
  }

  insert(task) {
    if (this.has(task.tid) || this.tasks.length >= MAX_TASKS) {
      return false;
    }
    this.index[task.tid] = this.tasks.length;
    this.tasks.push(task);
    return true;
  }

  remove(tid) {
    if (!this.has(tid)) {
      return false;
    }
    const pos = this.index[tid];
    if (pos >= this.tasks.length) {
      throw new Error("stale index entry");
    }
    this.tasks.splice(pos, 1);
    this.reindexFrom(pos);
    return true;
  }

  reindexFrom(start) {
    let i = start;
    while (i < this.tasks.length) {
      this.index[this.tasks[i].tid] = i;
      i += 1;
    }
  }

  snapshot() {
    const rows = [];
    for (const task of this.tasks) {
      rows.push(task.toRow());
    }
    return rows;
  }

  restore(rows) {
    this.tasks = [];
    for (const row of rows) {
      this.tasks.push(Task.fromRow(row));
    }
    this.index = {};
    this.reindexFrom(0);
  }

  statusCounts() {
    const counts = { OPEN: 0, ACTIVE: 0, DONE: 0 };
    for (const task of this.tasks) {
      counts[task.status] += 1;
    }
    return counts;
  }
}

module.exports = {
  STATUS_OPEN,
  STATUS_ACTIVE,
  STATUS_DONE,
  MAX_TASKS,
  NO_DAY,
  Task,
  Store
};
