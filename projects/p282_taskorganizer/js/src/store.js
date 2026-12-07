"use strict";

const CAPACITY = 1024;

function statusOf(task) {
  if (task.progress >= 100) {
    return "done";
  }
  return "open";
}

function newTask(id, prio, dur, start, deadline, tag) {
  return {
    id,
    prio,
    dur,
    start,
    deadline,
    progress: 0,
    tag,
  };
}

class Store {
  constructor() {
    this.tasks = [];
    this.index = new Map();
  }

  size() {
    return this.tasks.length;
  }

  isFull() {
    return this.tasks.length >= CAPACITY;
  }

  find(id) {
    return this.index.get(id);
  }

  insert(task) {
    if (this.isFull() || this.index.has(task.id)) {
      return false;
    }
    this.tasks.push(task);
    this.index.set(task.id, task);
    return true;
  }

  remove(id) {
    const task = this.index.get(id);
    if (task === undefined) {
      return null;
    }
    this.index.delete(id);
    for (let i = 0; i < this.tasks.length; i += 1) {
      if (this.tasks[i].id === id) {
        this.tasks.splice(i, 1);
        break;
      }
    }
    return task;
  }

  replace(id, task) {
    if (!this.index.has(id)) {
      return false;
    }
    this.index.set(id, task);
    for (let i = 0; i < this.tasks.length; i += 1) {
      if (this.tasks[i].id === id) {
        this.tasks[i] = task;
        break;
      }
    }
    return true;
  }

  sortedTasks() {
    return this.tasks.slice().sort((left, right) => {
      if (left.id < right.id) {
        return -1;
      }
      if (left.id > right.id) {
        return 1;
      }
      return 0;
    });
  }
}

module.exports = { CAPACITY, statusOf, newTask, Store };
