"use strict";

const { metricValue, outlierRows } = require("./search");

function percentileIndex(n, pct) {
  return Math.floor(((n - 1) * pct) / 100);
}

function rollup(values) {
  const n = values.length;
  if (n === 0) {
    return { samples: 0, total: 0, mean: 0, median: 0, min: 0, max: 0, p90: 0, outliers: 0 };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    total += ordered[index];
  }
  return {
    samples: n,
    total,
    mean: Math.floor(total / n),
    median: ordered[percentileIndex(n, 50)],
    min: ordered[0],
    max: ordered[ordered.length - 1],
    p90: ordered[percentileIndex(n, 90)],
    outliers: 0,
  };
}

function reportStats(registry, metric, cls) {
  const values = registry.ordered().map((feed) => metricValue(feed, metric, cls));
  const stats = rollup(values);
  const rows = outlierRows(registry, metric, cls, stats.mean);
  stats.outliers = rows.length;
  return { stats, rows };
}

function renderFilterHeader(matched) {
  return `FILTER matched=${matched}`;
}

function renderFeedRow(feed, count, dwell, motion) {
  return `FEED cam=${feed.cam} zone=${feed.zone} fps=${feed.fps} conf=${feed.conf} windows=${feed.windows} count=${count} dwell=${dwell} motion=${motion} alerts=${feed.alerts}`;
}

function renderLeaderboardHeader(metric, ranked) {
  return `LEADERBOARD metric=${metric} ranked=${ranked}`;
}

function renderRank(position, cam, value) {
  return `RANK pos=${position} cam=${cam} value=${value}`;
}

function renderReport(metric, stats) {
  if (stats.samples === 0) {
    return `REPORT metric=${metric} samples=0`;
  }
  return `REPORT metric=${metric} samples=${stats.samples} total=${stats.total} mean=${stats.mean} median=${stats.median} min=${stats.min} max=${stats.max} p90=${stats.p90} outliers=${stats.outliers}`;
}

function renderOutlier(cam, value) {
  return `OUTLIER cam=${cam} value=${value}`;
}

module.exports = { percentileIndex, rollup, reportStats, renderFilterHeader, renderFeedRow, renderLeaderboardHeader, renderRank, renderReport, renderOutlier };
