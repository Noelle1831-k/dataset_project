"use strict";

class Task {
  constructor(tid, name, dur, prio, fixed) {
    this.tid = tid;
    this.name = name;
    this.dur = dur;
    this.prio = prio;
    this.fixed = fixed;
  }

  copy() {
    return new Task(this.tid, this.name, this.dur, this.prio, this.fixed);
  }
}

class Store {
  constructor() {
    this.tasks = new Map();
    this.order = [];
    this.work = 480;
    this.brk = 15;
    this.applied = 0;
    this.limit = 128;
  }

  size() {
    return this.order.length;
  }

  get(tid) {
    if (this.tasks.has(tid)) {
      return this.tasks.get(tid);
    }
    return null;
  }

  has(tid) {
    return this.tasks.has(tid);
  }

  insert(task) {
    if (this.tasks.has(task.tid)) {
      return false;
    }
    if (this.order.length >= this.limit) {
      return false;
    }
    this.tasks.set(task.tid, task);
    this.order.push(task.tid);
    return true;
  }

  remove(tid) {
    if (!this.tasks.has(tid)) {
      return null;
    }
    this.tasks.delete(tid);
    let pos = 0;
    while (pos < this.order.length) {
      if (this.order[pos] === tid) {
        this.order.splice(pos, 1);
        break;
      }
      pos += 1;
    }
    return tid;
  }

  snapshot() {
    const snap = { work: this.work, brk: this.brk, tasks: new Map(), order: [] };
    for (const tid of this.order) {
      snap.order.push(tid);
      snap.tasks.set(tid, this.tasks.get(tid).copy());
    }
    return snap;
  }

  restore(snap) {
    this.work = snap.work;
    this.brk = snap.brk;
    this.order = snap.order.slice();
    this.tasks = new Map();
    for (const tid of snap.order) {
      this.tasks.set(tid, snap.tasks.get(tid).copy());
    }
  }

  idsSorted() {
    return this.order.slice().sort((a, b) => a - b);
  }

  capacity() {
    return this.work;
  }
}

module.exports = { Task, Store };
