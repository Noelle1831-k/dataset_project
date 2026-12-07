"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function evaluateMetrics(tasks) {
  const total = tasks.length;
  const pending = tasks.filter((task) => task.status === "PENDING").length;
  const active = tasks.filter((task) => task.status === "ACTIVE").length;
  const done = tasks.filter((task) => task.status === "DONE").length;
  const scheduled = tasks.filter((task) => task.start >= 0).length;
  const schedMinutes = tasks.reduce(
    (totalMinutes, task) => totalMinutes + (task.start >= 0 ? task.duration : 0), 0
  );
  const priorities = tasks.map((task) => task.priority);
  const durations = tasks.map((task) => task.duration);
  const prioritySum = priorities.reduce((totalValue, value) => totalValue + value, 0);
  const durationSum = durations.reduce((totalValue, value) => totalValue + value, 0);
  const completionBp = total === 0 ? 0 : Math.floor((done * 10000) / total);
  const utilizationBp = Math.floor((schedMinutes * 10000) / 1440);
  const meanPriority = total === 0 ? 0 : Math.floor(prioritySum / total);
  const meanDuration = total === 0 ? 0 : Math.floor(durationSum / total);
  return {
    total, pending, active, done, scheduled, schedMinutes,
    completionBp, medianPriority: median(priorities),
    meanPriority, p90Priority: percentile90(priorities),
    meanDuration, utilizationBp,
  };
}

function renderReport(tasks) {
  const metrics = evaluateMetrics(tasks);
  return "REPORT total=" + metrics.total + " pending=" + metrics.pending +
    " active=" + metrics.active + " done=" + metrics.done +
    " scheduled=" + metrics.scheduled + " sched_minutes=" + metrics.schedMinutes +
    " completion_bp=" + metrics.completionBp +
    " median_priority=" + metrics.medianPriority +
    " mean_priority=" + metrics.meanPriority +
    " p90_priority=" + metrics.p90Priority +
    " mean_duration=" + metrics.meanDuration +
    " utilization_bp=" + metrics.utilizationBp;
}

module.exports = { evaluateMetrics, renderReport };
