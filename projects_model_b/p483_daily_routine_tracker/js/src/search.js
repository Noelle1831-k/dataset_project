"use strict";

const { evaluateMetrics, metricValue } = require("./metrics");

function evaluateEligible(routines, options) {
  const rows = [];
  for (const routine of routines) {
    const stats = evaluateMetrics(routine);
    if (options.priority !== undefined && stats.priority !== options.priority) {
      continue;
    }
    if (metricValue(stats, options.metric) < options.minimum) continue;
    rows.push(stats);
  }
  return rows;
}

function compareRows(left, right, metric) {
  const leftValue = metricValue(left, metric);
  const rightValue = metricValue(right, metric);
  if (leftValue !== rightValue) return rightValue - leftValue;
  if (left.adherence !== right.adherence) return right.adherence - left.adherence;
  if (left.priority !== right.priority) return right.priority - left.priority;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function evaluateLeaderboard(routines, options) {
  const rows = evaluateEligible(routines, options);
  rows.sort((left, right) => compareRows(left, right, options.metric));
  return rows.slice(0, options.limit);
}

module.exports = { evaluateLeaderboard, evaluateEligible, compareRows };
