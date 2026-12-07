"use strict";

// Integer aggregate statistics and report line formatting.

const store = require("./store");

function medianMinutes(durations) {
  if (durations.length === 0) {
    return 0;
  }
  durations.sort((a, b) => a - b);
  const size = durations.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return durations[mid];
  }
  return Math.floor((durations[mid - 1] + durations[mid]) / 2);
}

function priorityHistogram(tasks) {
  const hist = [0, 0, 0, 0, 0, 0];
  for (const task of tasks) {
    hist[task.prio] += 1;
  }
  return hist;
}

function conflictedTasks(st) {
  let count = 0;
  for (const task of st.values()) {
    if (st.overlaps(task.start, task.dur, task.tid)) {
      count += 1;
    }
  }
  return count;
}

function utilizationBp(total) {
  return Math.floor(total * 10000 / store.DAY_MIN);
}

function statsReport(st) {
  const rows = st.values();
  const count = rows.length;
  const durations = [];
  let total = 0;
  for (const task of rows) {
    durations.push(task.dur);
    total += task.dur;
  }
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
  }
  const median = medianMinutes(durations);
  const hist = priorityHistogram(rows);
  const parts = ["STATS", count, total, mean, median, utilizationBp(total)];
  parts.push(conflictedTasks(st));
  parts.push(st.freeMinutes());
  for (const bucket of hist) {
    parts.push(bucket);
  }
  return parts.join(" ");
}

module.exports = { medianMinutes, priorityHistogram, conflictedTasks, utilizationBp, statsReport };
