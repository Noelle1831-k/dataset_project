"use strict";

function taskStatus(task) {
  if (task.progress >= 100) {
    return "done";
  }
  if (task.progress >= 70) {
    return "progressing";
  }
  if (task.progress >= 30) {
    return "active";
  }
  return "plan";
}

function taskEnd(task) {
  if (task.slot <= 0) {
    return 0;
  }
  return task.slot + task.duration;
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    priority: task.priority,
    duration: task.duration,
    slot: task.slot,
    progress: task.progress,
  };
}

class Store {
  constructor() {
    this.tasks = new Map();
  }

  add(task) {
    this.tasks.set(task.id, task);
  }

  get(id) {
    return this.tasks.get(id);
  }

  has(id) {
    return this.tasks.has(id);
  }

  remove(id) {
    this.tasks.delete(id);
  }

  size() {
    return this.tasks.size;
  }

  ordered() {
    const ids = Array.from(this.tasks.keys()).sort((a, b) => a - b);
    return ids.map((id) => this.tasks.get(id));
  }

  freeSlot(task, start) {
    for (const other of this.tasks.values()) {
      if (other.id === task.id || other.slot <= 0) {
        continue;
      }
      if (start < taskEnd(other) && other.slot < start + task.duration) {
        return start + 1;
      }
    }
    return start;
  }

  snapshot() {
    const saved = new Map();
    for (const [id, task] of this.tasks) {
      saved.set(id, cloneTask(task));
    }
    return saved;
  }

  restore(snapshot) {
    this.tasks = snapshot;
  }
}

module.exports = { Store, cloneTask, taskStatus, taskEnd };
