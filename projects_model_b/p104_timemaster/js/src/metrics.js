"use strict";

const { CAPACITY_PER_DAY } = require("./domain");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function nearestRank(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const rank = Math.floor((pct * size + 99) / 100);
  let index = rank - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= size) {
    index = size - 1;
  }
  return ordered[index];
}

function evaluateMetrics(tasks, scopeLabel, dayCount) {
  const count = tasks.length;
  let minutes = 0;
  let done = 0;
  let pending = 0;
  let skipped = 0;
  let doneMinutes = 0;
  const durations = [];
  for (const task of tasks) {
    minutes += task.dur;
    durations.push(task.dur);
    if (task.state === "done") {
      done += 1;
      doneMinutes += task.dur;
    } else if (task.state === "pending") {
      pending += 1;
    } else {
      skipped += 1;
    }
  }
  const capacity = dayCount > 0 ? CAPACITY_PER_DAY * dayCount : CAPACITY_PER_DAY;
  const util = count > 0 ? Math.floor((doneMinutes * 10000) / capacity) : 0;
  const eff = count > 0 ? Math.floor((done * 10000) / count) : 0;
  return {
    scope: scopeLabel,
    count: count,
    minutes: minutes,
    done: done,
    pending: pending,
    skipped: skipped,
    util: util,
    median: lowerMedian(durations),
    p90: nearestRank(durations, 90),
    eff: eff,
  };
}

function renderReport(stats) {
  return `OK REPORT scope=${stats.scope} count=${stats.count} minutes=${stats.minutes} `
    + `done=${stats.done} pending=${stats.pending} skipped=${stats.skipped} `
    + `util=${stats.util} median=${stats.median} p90=${stats.p90} eff=${stats.eff}`;
}

module.exports = { lowerMedian, nearestRank, evaluateMetrics, renderReport };
