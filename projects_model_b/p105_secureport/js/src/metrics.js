'use strict';

function evaluateMetrics(entries) {
  const scores = entries.map((entry) => entry.risk).sort((left, right) => left - right);
  const count = scores.length;
  if (count === 0) {
    return { count: 0, blocked: 0, mean: 0, median: 0, min: 0, max: 0, p90: 0 };
  }
  let total = 0;
  for (const score of scores) total += score;
  const blocked = scores.filter((score) => score >= 700).length;
  return {
    count,
    blocked,
    mean: Math.floor(total / count),
    median: scores[Math.floor((count - 1) / 2)],
    min: scores[0],
    max: scores[count - 1],
    p90: scores[Math.floor(((count - 1) * 90) / 100)],
  };
}

function renderReport(metrics) {
  return `REPORT active=${metrics.count} blocked=${metrics.blocked} mean=${metrics.mean} `
    + `median=${metrics.median} min=${metrics.min} max=${metrics.max} p90=${metrics.p90}`;
}

function buildReport(entries) {
  return renderReport(evaluateMetrics(entries));
}

module.exports = { evaluateMetrics, renderReport, buildReport };
