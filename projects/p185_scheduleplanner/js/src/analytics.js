"use strict";

const query = require("./query");
const store = require("./store");

const PER_MILLE = 1000;

function meanDuration(tasks) {
  let total = 0;
  for (let i = 0; i < tasks.length; i += 1) {
    total += tasks[i].dur;
  }
  if (tasks.length === 0) {
    return 0;
  }
  return Math.floor(total / tasks.length);
}

function medianDuration(tasks) {
  if (tasks.length === 0) {
    return 0;
  }
  const durations = [];
  for (let i = 0; i < tasks.length; i += 1) {
    durations.push(tasks[i].dur);
  }
  durations.sort(function ascending(left, right) {
    return left - right;
  });
  return durations[Math.floor((durations.length - 1) / 2)];
}

function plannedSpan(tasks) {
  let low = -1;
  let high = -1;
  let plannedMinutes = 0;
  for (let i = 0; i < tasks.length; i += 1) {
    const task = tasks[i];
    if (task.status === store.STATUS_PLANNED) {
      plannedMinutes += task.dur;
      if (low < 0 || task.start < low) {
        low = task.start;
      }
      if (high < 0 || task.end > high) {
        high = task.end;
      }
    }
  }
  if (low < 0 || high <= low) {
    return [0, 0];
  }
  return [high - low, plannedMinutes];
}

function utilization(tasks) {
  const span = plannedSpan(tasks)[0];
  const plannedMinutes = plannedSpan(tasks)[1];
  if (span <= 0) {
    return 0;
  }
  return Math.floor((plannedMinutes * PER_MILLE) / span);
}

function statsLine(state) {
  const tasks = state.tasks;
  const pending = query.countStatus(state, store.STATUS_PENDING);
  const planned = query.countStatus(state, store.STATUS_PLANNED);
  const done = query.countStatus(state, store.STATUS_DONE);
  let totalDur = 0;
  for (let i = 0; i < tasks.length; i += 1) {
    totalDur += tasks[i].dur;
  }
  const span = plannedSpan(tasks)[0];
  return [
    "STATS",
    String(tasks.length),
    String(pending),
    String(planned),
    String(done),
    String(totalDur),
    String(meanDuration(tasks)),
    String(medianDuration(tasks)),
    String(span),
    String(utilization(tasks)),
  ].join(" ");
}

function report(state) {
  const lines = [statsLine(state)];
  lines.push(query.listTasks(state)[0]);
  lines.push("BEST " + String(state.tasks.length));
  return lines;
}

module.exports = {
  PER_MILLE,
  meanDuration,
  medianDuration,
  plannedSpan,
  utilization,
  statsLine,
  report,
};
