"use strict";

// Task container, lookups and half-open interval overlap checks.

const SLOT_MIN = 5;
const DAY_MIN = 1440;
const MAX_TASKS = 120;

class Task {
  constructor(tid, title, prio, start, dur) {
    this.tid = tid;
    this.title = title;
    this.prio = prio;
    this.start = start;
    this.dur = dur;
  }

  end() {
    return this.start + this.dur;
  }

  clone() {
    return new Task(this.tid, this.title, this.prio, this.start, this.dur);
  }
}

class Store {
  constructor() {
    this.tasks = new Map();
  }

  count() {
    return this.tasks.size;
  }

  get(tid) {
    if (!this.tasks.has(tid)) {
      return null;
    }
    return this.tasks.get(tid);
  }

  exists(tid) {
    return this.tasks.has(tid);
  }

  insert(task) {
    this.tasks.set(task.tid, task);
  }

  remove(tid) {
    if (!this.tasks.has(tid)) {
      return null;
    }
    const task = this.tasks.get(tid);
    this.tasks.delete(tid);
    return task;
  }

  values() {
    const rows = [];
    for (const task of this.tasks.values()) {
      rows.push(task);
    }
    return rows;
  }

  overlaps(start, dur, ignoreId) {
    const end = start + dur;
    for (const task of this.tasks.values()) {
      if (task.tid === ignoreId) {
        continue;
      }
      if (start < task.end() && task.start < end) {
        return true;
      }
    }
    return false;
  }

  freeMinutes() {
    let used = 0;
    for (const task of this.tasks.values()) {
      used += task.dur;
    }
    return DAY_MIN - used;
  }
}

module.exports = { SLOT_MIN, DAY_MIN, MAX_TASKS, Task, Store };
