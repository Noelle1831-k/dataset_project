"use strict";

const MAX_ALARMS = 8;
const HISTORY_DEPTH = 64;

class Task {
  constructor(tid, name, budget) {
    this.tid = tid;
    this.name = name;
    this.budget = budget;
    this.elapsed = 0;
    this.since = -1;
    this.alarms = [];
  }
}

function usageBps(task) {
  if (task.budget === 0) {
    return task.elapsed === 0 ? 0 : 10000;
  }
  const scaled = Math.floor((task.elapsed * 10000) / task.budget);
  return scaled < 10000 ? scaled : 10000;
}

class Store {
  constructor() {
    this.tasks = new Map();
  }

  add(task) {
    this.tasks.set(task.tid, task);
    return task;
  }

  get(tid) {
    return this.tasks.has(tid) ? this.tasks.get(tid) : null;
  }

  remove(tid) {
    this.tasks.delete(tid);
  }

  ids() {
    const keys = Array.from(this.tasks.keys());
    keys.sort((left, right) => left - right);
    return keys;
  }

  ordered() {
    return this.ids().map((tid) => this.tasks.get(tid));
  }

  size() {
    return this.tasks.size;
  }

  snapshot() {
    const clone = new Store();
    const keys = this.ids();
    for (let index = 0; index < keys.length; index += 1) {
      const source = this.tasks.get(keys[index]);
      const copy = new Task(source.tid, source.name, source.budget);
      copy.elapsed = source.elapsed;
      copy.since = source.since;
      copy.alarms = source.alarms.slice();
      clone.tasks.set(copy.tid, copy);
    }
    return clone;
  }
}

module.exports = {
  MAX_ALARMS: MAX_ALARMS,
  HISTORY_DEPTH: HISTORY_DEPTH,
  Task: Task,
  Store: Store,
  usageBps: usageBps
};
