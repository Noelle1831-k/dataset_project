"use strict";

const { totalsFor } = require("./domain");

const METRICS = ["count", "dwell", "motion"];

function metricValue(feed, metric, cls) {
  const totals = totalsFor(feed, cls);
  return totals[METRICS.indexOf(metric)];
}

function filterFeeds(registry, options) {
  const settings = options || {};
  const rows = [];
  for (const feed of registry.ordered()) {
    if (settings.zone !== undefined && settings.zone !== null && feed.zone !== settings.zone) {
      continue;
    }
    if (settings.maxConf !== undefined && settings.maxConf !== null && feed.conf > settings.maxConf) {
      continue;
    }
    const [count, dwell, motion] = totalsFor(feed, settings.cls);
    if (settings.minDwell !== undefined && settings.minDwell !== null && dwell < settings.minDwell) {
      continue;
    }
    rows.push({ feed, count, dwell, motion });
  }
  return rows;
}

function leaderboard(registry, metric, k, options) {
  const settings = options || {};
  const rows = [];
  for (const feed of registry.ordered()) {
    if (settings.zone !== undefined && settings.zone !== null && feed.zone !== settings.zone) {
      continue;
    }
    const value = metricValue(feed, metric, settings.cls);
    if (value <= 0) {
      continue;
    }
    rows.push({ cam: feed.cam, value });
  }
  rows.sort((left, right) => (right.value - left.value) || (left.cam < right.cam ? -1 : left.cam > right.cam ? 1 : 0));
  return rows.slice(0, k);
}

function outlierRows(registry, metric, cls, mean) {
  if (mean <= 0) {
    return [];
  }
  const limit = 2 * mean;
  const rows = [];
  for (const feed of registry.ordered()) {
    const value = metricValue(feed, metric, cls);
    if (value > limit) {
      rows.push({ cam: feed.cam, value });
    }
  }
  rows.sort((left, right) => (right.value - left.value) || (left.cam < right.cam ? -1 : left.cam > right.cam ? 1 : 0));
  return rows;
}

module.exports = { METRICS, metricValue, filterFeeds, leaderboard, outlierRows };
