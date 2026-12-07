"use strict";

const MAX_TASKS = 512;
const HISTORY_LIMIT = 96;
const DAY_CAPACITY = 480;
const HORIZON_DAYS = 365;

function makeTask(tid, name, dur, deadline, prio) {
  return { tid: tid, name: name, dur: dur, deadline: deadline, prio: prio };
}

class Store {
  constructor() {
    this.items = [];
  }

  count() {
    return this.items.length;
  }

  isFull() {
    return this.items.length >= MAX_TASKS;
  }

  indexOf(tid) {
    for (let position = 0; position < this.items.length; position += 1) {
      if (this.items[position].tid === tid) {
        return position;
      }
    }
    return -1;
  }

  find(tid) {
    const position = this.indexOf(tid);
    if (position < 0) {
      return null;
    }
    return this.items[position];
  }

  add(tid, name, dur, deadline, prio) {
    const task = makeTask(tid, name, dur, deadline, prio);
    this.items.push(task);
    return task;
  }

  removeAt(position) {
    const removed = this.items[position];
    this.items.splice(position, 1);
    return removed;
  }

  snapshot() {
    const records = [];
    for (let i = 0; i < this.items.length; i += 1) {
      const task = this.items[i];
      records.push([task.tid, task.name, task.dur, task.deadline, task.prio]);
    }
    return records;
  }

  restore(records) {
    this.items = [];
    for (let i = 0; i < records.length; i += 1) {
      const record = records[i];
      this.items.push(makeTask(record[0], record[1], record[2], record[3], record[4]));
    }
  }
}

module.exports = {
  MAX_TASKS,
  HISTORY_LIMIT,
  DAY_CAPACITY,
  HORIZON_DAYS,
  makeTask,
  Store,
};
