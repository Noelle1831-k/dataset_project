"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) return values[middle];
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function p90(values) {
  if (values.length === 0) return 0;
  const rank = Math.floor((9 * values.length + 9) / 10);
  return values[rank - 1];
}

function evaluateMetrics(repo) {
  const counts = repo.counts();
  const durations = [];
  let pendingLoad = 0;
  for (const task of repo.tasks.values()) {
    durations.push(task.duration);
    if (task.status === "pending") pendingLoad += task.duration;
  }
  durations.sort((a, b) => a - b);
  const longTasks = durations.filter((value) => value > 120).length;
  return {
    tasks: counts.total,
    pending: counts.pending,
    done: counts.done,
    total: counts.duration,
    mean: counts.total === 0 ? 0 : Math.floor(counts.duration / counts.total),
    median: median(durations),
    p90: p90(durations),
    long: longTasks,
    load: pendingLoad,
    alert: pendingLoad > 480 ? "high" : "normal",
  };
}

function report(repo) {
  const data = evaluateMetrics(repo);
  return `REPORT tasks=${data.tasks} pending=${data.pending} done=${data.done} ` +
    `total=${data.total} mean=${data.mean} median=${data.median} p90=${data.p90} ` +
    `long=${data.long} load=${data.load} alert=${data.alert}`;
}

module.exports = { evaluateMetrics, report };
