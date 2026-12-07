"use strict";

const { computeTrend } = require("./analytics");
const { listSeries } = require("./store");

function sortRows(rows) {
  return rows.sort((left, right) => {
    if (left.slope !== right.slope) {
      return right.slope - left.slope;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
}

function rankSeries(store, limit) {
  const rows = [];
  for (const series of listSeries(store)) {
    const trend = computeTrend(series);
    if (trend === null) {
      continue;
    }
    rows.push({ id: series.id, slope: trend.slope });
  }
  sortRows(rows);
  const kept = Math.min(limit, rows.length);
  return rows.slice(0, kept);
}

function bestSeries(store) {
  const rows = rankSeries(store, 1);
  if (rows.length === 0) {
    return null;
  }
  return rows[0].id;
}

module.exports = { sortRows, rankSeries, bestSeries };
