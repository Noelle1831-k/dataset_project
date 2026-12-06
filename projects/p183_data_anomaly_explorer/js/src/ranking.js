"use strict";

const { describe, deviation, scoreBp } = require("./analytics");
const { collectMetric } = require("./store");

function compareRows(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.dev !== right.dev) {
    return right.dev - left.dev;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function rankTop(store, metric, k) {
  const stats = describe(store, metric);
  const rows = [];
  const items = collectMetric(store, metric);
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    const dev = deviation(item.value, stats.mean);
    const score = scoreBp(dev, stats.scale);
    rows.push({ score, dev, id: item.id, value: item.value });
  }
  rows.sort(compareRows);
  return rows.slice(0, k);
}

function scanAnomalies(store, metric, bp, k) {
  const stats = describe(store, metric);
  const items = collectMetric(store, metric);
  const flagged = [];
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    const dev = deviation(item.value, stats.mean);
    const score = scoreBp(dev, stats.scale);
    if (score >= bp) {
      flagged.push({ score, dev, id: item.id, value: item.value });
    }
  }
  flagged.sort(compareRows);
  return { total: flagged.length, rows: flagged.slice(0, k) };
}

module.exports = { compareRows, rankTop, scanAnomalies };
