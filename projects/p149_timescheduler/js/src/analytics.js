"use strict";

const query = require("./query");

function medianDuration(tasks) {
  if (tasks.length === 0) {
    return 0;
  }
  const values = tasks.map(function value(task) {
    return task.duration;
  }).sort(function ascending(a, b) {
    return a - b;
  });
  return values[Math.floor((values.length - 1) / 2)];
}

function utilizationBps(state) {
  if (!state.hasPlan) {
    return 0;
  }
  const width = state.lastEnd - state.lastStart;
  if (width <= 0) {
    return 0;
  }
  return Math.floor((state.lastUsed * 10000) / width);
}

function buildStats(state) {
  const tasks = state.tasks;
  const total = tasks.length;
  const pending = query.pendingTasks(state).length;
  const done = query.doneTasks(state).length;
  const scheduled = query.countScheduled(state);
  let minutes = 0;
  for (let index = 0; index < tasks.length; index += 1) {
    minutes += tasks[index].duration;
  }
  const average = total > 0 ? Math.floor(minutes / total) : 0;
  const median = medianDuration(tasks);
  const utilization = utilizationBps(state);
  return [total, pending, done, scheduled, minutes, average, median, utilization];
}

function statsCommand(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const values = buildStats(state);
  return ["STATS " + values.join(" ")];
}

module.exports = {
  medianDuration: medianDuration,
  utilizationBps: utilizationBps,
  buildStats: buildStats,
  statsCommand: statsCommand,
};
