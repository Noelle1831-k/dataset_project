"use strict";

const DAY_COUNT = 7;

function makeTask(taskId, title, day, start, dur, prio) {
  return {
    id: taskId,
    title: title,
    day: day,
    start: start,
    dur: dur,
    prio: prio,
    status: "OPEN",
  };
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    day: task.day,
    start: task.start,
    dur: task.dur,
    prio: task.prio,
    status: task.status,
  };
}

function taskEnd(task) {
  return task.start + task.dur;
}

function earlier(a, b) {
  if (a.start !== b.start) {
    return a.start < b.start;
  }
  return a.id < b.id;
}

class Store {
  constructor() {
    this.tasks = new Map();
    this.byDay = [];
    for (let day = 0; day < DAY_COUNT; day += 1) {
      this.byDay.push([]);
    }
  }

  has(taskId) {
    return this.tasks.has(taskId);
  }

  get(taskId) {
    return this.tasks.get(taskId) || null;
  }

  size() {
    return this.tasks.size;
  }

  ids() {
    return Array.from(this.tasks.keys());
  }

  add(task) {
    const bucket = this.byDay[task.day];
    let pos = 0;
    while (pos < bucket.length) {
      const other = this.tasks.get(bucket[pos]);
      if (earlier(task, other)) {
        break;
      }
      pos += 1;
    }
    bucket.splice(pos, 0, task.id);
    this.tasks.set(task.id, task);
  }

  remove(taskId) {
    const task = this.tasks.get(taskId);
    if (!task) {
      return null;
    }
    this.tasks.delete(taskId);
    const bucket = this.byDay[task.day];
    for (let i = 0; i < bucket.length; i += 1) {
      if (bucket[i] === taskId) {
        bucket.splice(i, 1);
        break;
      }
    }
    return task;
  }

  reindex(taskId, oldDay) {
    const bucket = this.byDay[oldDay];
    for (let i = 0; i < bucket.length; i += 1) {
      if (bucket[i] === taskId) {
        bucket.splice(i, 1);
        break;
      }
    }
    const task = this.tasks.get(taskId);
    const target = this.byDay[task.day];
    let pos = 0;
    while (pos < target.length) {
      const other = this.tasks.get(target[pos]);
      if (earlier(task, other)) {
        break;
      }
      pos += 1;
    }
    target.splice(pos, 0, taskId);
  }

  dayTasks(day) {
    return this.byDay[day].map((taskId) => this.tasks.get(taskId));
  }

  allTasks() {
    return this.ids()
      .sort((a, b) => (a < b ? -1 : a > b ? 1 : 0))
      .map((taskId) => this.tasks.get(taskId));
  }
}

module.exports = {
  DAY_COUNT,
  makeTask,
  cloneTask,
  taskEnd,
  Store,
};
