"use strict";

function mean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function evaluateMetrics(registry) {
  const rivals = Object.values(registry.rivals);
  const totals = [];
  for (const rival of rivals) {
    if (rival.runs > 0) totals.push(rival.total);
  }
  const average = mean(totals);
  let best = 0;
  for (const value of totals) {
    if (value > best) best = value;
  }
  const outliers = totals.filter((value) => value > 2 * average).length;
  return {
    rivals: rivals.length,
    scored: totals.length,
    runs: registry.runTotal(),
    total: totals.reduce((sum, value) => sum + value, 0),
    best,
    mean: average,
    median: median(totals),
    p90: percentile(totals, 90),
    outliers,
  };
}

function renderStats(summary) {
  return `STATS rivals=${summary.rivals} scored=${summary.scored} runs=${summary.runs} `
    + `total=${summary.total} best=${summary.best} mean=${summary.mean} median=${summary.median} `
    + `p90=${summary.p90} outliers=${summary.outliers}`;
}

function renderBoard(rows, eligible) {
  const lines = [`BOARD count=${rows.length} eligible=${eligible}`];
  rows.forEach((rival, index) => {
    lines.push(`RANK rank=${index + 1} id=${rival.id} total=${rival.total} best=${rival.best} runs=${rival.runs}`);
  });
  return lines;
}

module.exports = { mean, median, percentile, evaluateMetrics, renderStats, renderBoard };
