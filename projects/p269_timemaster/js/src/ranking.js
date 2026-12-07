"use strict";

const store = require("./store");

function sortTasks(tasks) {
  const ordered = tasks.slice();
  ordered.sort(function (a, b) {
    if (a.prio !== b.prio) {
      return b.prio - a.prio;
    }
    if (a.rem !== b.rem) {
      return a.rem - b.rem;
    }
    if (a.id === b.id) {
      return 0;
    }
    return a.id < b.id ? -1 : 1;
  });
  return ordered;
}

function orderActive(state) {
  return sortTasks(store.activeTasks(state));
}

function rankReport(state, k) {
  const pool = orderActive(state);
  const limit = k < pool.length ? k : pool.length;
  const lines = ["OK RANK " + limit];
  let pos = 1;
  while (pos <= limit) {
    const task = pool[pos - 1];
    lines.push("R " + pos + " " + task.id + " " + task.prio + " " + task.rem);
    pos += 1;
  }
  return lines;
}

function bestTask(state) {
  const pool = orderActive(state);
  if (pool.length === 0) {
    return null;
  }
  return pool[0];
}

module.exports = { sortTasks, orderActive, rankReport, bestTask };
