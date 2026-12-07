"use strict";

class Task {
  constructor(ident, title, priority, start, duration, tag) {
    this.ident = ident;
    this.title = title;
    this.priority = priority;
    this.start = start;
    this.duration = duration;
    this.tag = tag;
  }

  finish() {
    return this.start + this.duration;
  }

  clone() {
    return new Task(this.ident, this.title, this.priority,
      this.start, this.duration, this.tag);
  }

  fields() {
    return [this.ident, this.priority, this.start, this.duration];
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  has(ident) {
    return this.items.has(ident);
  }

  get(ident) {
    return this.items.get(ident);
  }

  insert(task) {
    this.items.set(task.ident, task);
  }

  remove(ident) {
    const task = this.items.get(ident);
    if (task === undefined) {
      return null;
    }
    this.items.delete(ident);
    return task;
  }

  replace(task) {
    this.items.set(task.ident, task);
  }

  count() {
    return this.items.size;
  }

  allTasks() {
    return Array.from(this.items.values());
  }
}

module.exports = { Task, Store };
