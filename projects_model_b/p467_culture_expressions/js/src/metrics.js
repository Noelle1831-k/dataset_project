"use strict";

function percentile(sorted, percent) {
  if (sorted.length === 0) return 0;
  return sorted[Math.floor((percent * sorted.length + 99) / 100) - 1];
}

function medianOf(sorted) {
  if (sorted.length === 0) return 0;
  const middle = Math.floor(sorted.length / 2);
  if (sorted.length % 2 === 1) return sorted[middle];
  return Math.floor((sorted[middle - 1] + sorted[middle]) / 2);
}

function evaluateMetrics(store) {
  const items = store.ordered();
  const scores = items.map((expr) => expr.score).sort((a, b) => a - b);
  let total = 0;
  for (const expr of items) total += expr.score;
  const count = items.length;
  const ranked = items.slice().sort((left, right) => {
    if (right.score !== left.score) return right.score - left.score;
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return {
    count,
    active: items.filter((expr) => expr.status === "active").length,
    regions: new Set(items.map((expr) => expr.region)).size,
    high: items.filter((expr) => expr.score >= 9000).length,
    mean: count === 0 ? 0 : Math.floor(total / count),
    median: medianOf(scores),
    p90: percentile(scores, 90),
    top: ranked.length === 0 ? "-" : ranked[0].id,
  };
}

function renderReport(store, args) {
  if (Object.keys(args).length > 0) return ["ERR ARG"];
  const stats = evaluateMetrics(store);
  return [`REPORT ENTRIES=${stats.count} ACTIVE=${stats.active} REGIONS=${stats.regions} HIGH=${stats.high} MEAN=${stats.mean} MEDIAN=${stats.median} P90=${stats.p90} TOP=${stats.top}`];
}

module.exports = { percentile, medianOf, evaluateMetrics, renderReport };
