"use strict";

const { taskScore } = require("./domain");

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return 0;
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function evaluateMetrics(registry) {
  const totals = registry.totals();
  const count = registry.count();
  const remaining = registry.budget - totals.used;
  const utilization = Math.floor(totals.used * 10000 / registry.budget);
  const scores = registry.state.tasks.map((task) => taskScore(task));
  const priorities = registry.state.tasks.map((task) => task.priority);
  const average = scores.length === 0 ? 0 : Math.floor(
    scores.reduce((sum, score) => sum + score, 0) / count);
  const medianScore = scores.length === 0 ? 0 : median(scores);
  const p90 = scores.length === 0 ? 0 : percentile(scores, 90);
  const maximum = scores.length === 0 ? 0 : Math.max(...scores);
  const medianPriority = median(priorities);
  return [
    `OK REPORT tasks=${count} pending=${totals.pending} ` +
      `active=${totals.active} done=${totals.done}`,
    `STAT planned=${totals.planned} used=${totals.used} ` +
      `remaining=${remaining} utilization_bp=${utilization}`,
    `SCORE avg=${average} median=${medianScore} p90=${p90} ` +
      `max=${maximum} priority_median=${medianPriority}`,
  ];
}

module.exports = { evaluateMetrics };
