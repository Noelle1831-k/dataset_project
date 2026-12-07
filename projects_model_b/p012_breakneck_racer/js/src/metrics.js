"use strict";

function evaluateMetrics(repository) {
  const values = repository.cars().map((car) => car.points);
  const total = values.reduce((sum, value) => sum + value, 0);
  const mean = values.length === 0 ? 0 : Math.floor(total / values.length);
  const sorted = values.slice().sort((left, right) => left - right);
  let median = 0;
  if (sorted.length > 0) {
    const middle = Math.floor(sorted.length / 2);
    if (sorted.length % 2 === 1) {
      median = sorted[middle];
    } else {
      median = Math.floor((sorted[middle - 1] + sorted[middle]) / 2);
    }
  }
  return { total, mean, median, count: values.length };
}

function formatSummary(repository) {
  const stats = evaluateMetrics(repository);
  return "SUMMARY cars=" + stats.count + " total=" + stats.total + " mean=" + stats.mean
    + " median=" + stats.median + " races=" + repository.totalRaces();
}

function formatError(code) {
  return "ERR " + (code || "INTERNAL");
}

module.exports = { evaluateMetrics, formatSummary, formatError };
