"use strict";

const { statusOf } = require("./store");

function scoreOf(task) {
  let capped = task.dur;
  if (capped > 600) {
    capped = 600;
  }
  return task.prio * 1000 + (100 - task.progress) * 3 + (600 - capped);
}

function rankTasks(store, limit) {
  const candidates = [];
  let index = 0;
  while (index < store.tasks.length) {
    const task = store.tasks[index];
    if (statusOf(task) === "open") {
      candidates.push(task);
    }
    index += 1;
  }
  candidates.sort((left, right) => {
    const gap = scoreOf(right) - scoreOf(left);
    if (gap !== 0) {
      return gap;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return candidates.slice(0, limit);
}

function planSlots(store) {
  const candidates = [];
  for (const task of store.tasks) {
    if (statusOf(task) === "open") {
      candidates.push(task);
    }
  }
  candidates.sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    if (left.dur !== right.dur) {
      return left.dur - right.dur;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const plan = [];
  let cursor = 0;
  for (const task of candidates) {
    let effective = task.start;
    if (effective < cursor) {
      effective = cursor;
    }
    cursor = effective + task.dur;
    plan.push([task.id, effective, cursor, effective - task.start]);
  }
  return plan;
}

module.exports = { scoreOf, rankTasks, planSlots };
