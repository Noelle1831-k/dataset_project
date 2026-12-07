"use strict";

// Integer-only statistical rollups for REPORT.
const { OUTLIER_MARGIN, scoreOf } = require("./domain");

function calculateStats(scores) {
  if (scores.length === 0) {
    return { mean: 0, median: 0, p90: 0, max: 0, min: 0, outliers: 0 };
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  let total = 0;
  for (const score of ordered) total += score;
  const count = ordered.length;
  const mean = Math.floor(total / count);
  const median = ordered[Math.floor((count - 1) / 2)];
  const p90Rank = Math.floor((90 * count + 99) / 100);
  const p90 = ordered[p90Rank - 1];
  let outliers = 0;
  for (const score of ordered) {
    if (Math.abs(score - mean) > OUTLIER_MARGIN) outliers += 1;
  }
  return { mean, median, p90, max: ordered[count - 1],
    min: ordered[0], outliers };
}

function evaluateMetrics(registry) {
  const items = registry.allItems();
  const scores = items.map((item) => scoreOf(item));
  const bands = registry.statusCounts();
  const stats = calculateStats(scores);
  return [
    `SUMMARY skills=${items.length} ready=${bands.READY} ` +
      `training=${bands.TRAINING} blocked=${bands.BLOCKED}`,
    `STATS mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
      `max=${stats.max} min=${stats.min} outliers=${stats.outliers}`,
  ];
}

module.exports = { calculateStats, evaluateMetrics };
