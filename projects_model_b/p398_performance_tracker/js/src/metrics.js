"use strict";

const { METRICS, bestMetric, performanceBand, totalScore } = require("./domain");

function computeReport(player, updates) {
  const values = METRICS.map((metric) => player.metrics[metric]);
  const ordered = [...values].sort((left, right) => left - right);
  const total = totalScore(player);
  return {
    total,
    mean: Math.floor(total / METRICS.length),
    median: ordered[Math.floor(ordered.length / 2)],
    spread: ordered[ordered.length - 1] - ordered[0],
    best: bestMetric(player),
    band: performanceBand(total),
    updates,
    values,
  };
}

function renderReport(player, stats) {
  const [speed, agility, accuracy] = stats.values;
  return `OK REPORT player=${player.name} sport=${player.sport} ` +
    `speed=${speed} agility=${agility} accuracy=${accuracy} ` +
    `total=${stats.total} mean=${stats.mean} median=${stats.median} ` +
    `spread=${stats.spread} best=${stats.best} band=${stats.band} updates=${stats.updates}`;
}

function renderFilter(metric, minimum, sport, limit, matched, entries) {
  return `OK FILTER metric=${metric} min=${minimum} sport=${sport} limit=${limit} ` +
    `matched=${matched} entries=${entries}`;
}

function renderLeaderboard(metric, top, available, entries) {
  return `OK LEADERBOARD metric=${metric} top=${top} available=${available} entries=${entries}`;
}

module.exports = { computeReport, renderReport, renderFilter, renderLeaderboard };
