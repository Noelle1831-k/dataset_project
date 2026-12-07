"use strict";

const storeModule = require("./store");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const size = ordered.length;
  if (size % 2 === 1) {
    return ordered[Math.floor(size / 2)];
  }
  const low = ordered[size / 2 - 1];
  const high = ordered[size / 2];
  return Math.floor((low + high) / 2);
}

function countOver(store) {
  let total = 0;
  const tasks = store.ordered();
  for (let index = 0; index < tasks.length; index += 1) {
    const task = tasks[index];
    if (task.budget > 0 && storeModule.usageBps(task) >= 10000) {
      total += 1;
    }
  }
  return total;
}

function countAlerts(store) {
  let total = 0;
  const tasks = store.ordered();
  for (let index = 0; index < tasks.length; index += 1) {
    const task = tasks[index];
    for (let slot = 0; slot < task.alarms.length; slot += 1) {
      if (task.alarms[slot] <= task.elapsed) {
        total += 1;
      }
    }
  }
  return total;
}

function runStats(store, args) {
  if (args.length !== 0) {
    return { ok: false, line: "ERR ARGS" };
  }
  const tasks = store.ordered();
  const values = [];
  let total = 0;
  let running = 0;
  for (let index = 0; index < tasks.length; index += 1) {
    const task = tasks[index];
    total += task.elapsed;
    values.push(task.elapsed);
    if (task.since >= 0) {
      running += 1;
    }
  }
  const count = tasks.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = medianOf(values);
  const peak = values.length > 0 ? Math.max.apply(null, values) : 0;
  const line = "STATS n=" + count + " total=" + total + " mean=" + mean +
    " median=" + median + " max=" + peak + " running=" + running +
    " over=" + countOver(store) + " alerts=" + countAlerts(store);
  return { ok: true, line: line };
}

module.exports = {
  medianOf: medianOf,
  countOver: countOver,
  countAlerts: countAlerts,
  runStats: runStats
};
