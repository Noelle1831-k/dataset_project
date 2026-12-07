"use strict";

const analytics = require("./analytics");
const query = require("./query");

function buildEntries(store) {
  const entries = [];
  for (const series of store.ordered()) {
    entries.push({ series, trend: analytics.trendMetrics(series, 0) });
  }
  return entries;
}

function compareKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] - right[index];
    }
  }
  return 0;
}

function sortEntries(entries, direction) {
  entries.sort((left, right) => compareKeys(
    query.orderKey(left, direction),
    query.orderKey(right, direction),
  ));
  return entries;
}

function truncate(entries, limit) {
  if (limit <= 0) {
    return [];
  }
  return entries.slice(0, limit);
}

function rows(entries) {
  const result = [];
  for (let index = 0; index < entries.length; index += 1) {
    const entry = entries[index];
    const trend = entry.trend;
    const series = entry.series;
    result.push(`ROW ${index + 1} ${series.id} ${series.name} score=${trend.score} vol=${trend.vol}`);
  }
  return result;
}

function rank(store, direction, limit) {
  const entries = query.collect(buildEntries(store), direction);
  const ordered = sortEntries(entries, direction);
  return truncate(ordered, limit);
}

module.exports = { buildEntries, compareKeys, sortEntries, truncate, rows, rank };
