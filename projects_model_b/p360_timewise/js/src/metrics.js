"use strict";

const { MAX_BPS, taskStatus, taskProgress } = require("./domain");

function medianPriority(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return 0;
  const middle = ordered.length / 2;
  if (ordered.length % 2 === 1) return ordered[Math.floor(middle)];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return 0;
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function renderReport(registry) {
  const tasks = registry.all();
  const counts = registry.counts();
  const totals = registry.totals();
  const size = tasks.length;
  const priorities = tasks.map((task) => task.priority);
  const estimates = tasks.map((task) => task.estimate);
  const completion = totals.estimate === 0
    ? 0 : Math.min(MAX_BPS, Math.floor(totals.spent * MAX_BPS / totals.estimate));
  const prioritySum = priorities.reduce((total, value) => total + value, 0);
  const average = size === 0 ? 0 : Math.floor(prioritySum * MAX_BPS / size);
  return `OK REPORT tasks=${size} open=${counts.OPEN} active=${counts.ACTIVE} done=${counts.DONE} estimate=${totals.estimate} spent=${totals.spent} completion_bps=${completion} avg_priority_bps=${average} median_priority=${medianPriority(priorities)} p90_estimate=${percentile90(estimates)}`;
}

function renderTask(task) {
  return `TASK id=${task.id} title=${task.title} priority=${task.priority} estimate=${task.estimate} spent=${task.spent} progress_bps=${taskProgress(task)} status=${taskStatus(task)}`;
}

module.exports = { medianPriority, percentile90, renderReport, renderTask };
