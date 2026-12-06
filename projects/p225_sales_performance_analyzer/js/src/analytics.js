"use strict";

const { expectRange, parseRegion } = require("./parser");

function integerMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function lowerMedian(sortedAmounts, count) {
  if (count <= 0) {
    return 0;
  }
  const index = Math.floor((count - 1) / 2);
  return sortedAmounts[index];
}

function computeStats(store, region) {
  let count = 0;
  let total = 0;
  let units = 0;
  let top = null;
  let bottom = null;
  const amounts = [];
  const reps = new Set();
  for (const rid of store.idsSorted()) {
    const rec = store.records.get(rid);
    if (region !== null && rec.region !== region) {
      continue;
    }
    count += 1;
    total += rec.amount;
    units += rec.units;
    amounts.push(rec.amount);
    reps.add(rec.rep);
    if (top === null || rec.amount > top) {
      top = rec.amount;
    }
    if (bottom === null || rec.amount < bottom) {
      bottom = rec.amount;
    }
  }
  amounts.sort((left, right) => left - right);
  const median = lowerMedian(amounts, count);
  const mean = integerMean(total, count);
  if (top === null) {
    top = 0;
  }
  if (bottom === null) {
    bottom = 0;
  }
  return {
    count: count, total: total, mean: mean, median: median,
    max: top, min: bottom, units: units, reps: reps.size,
  };
}

function renderStats(stats) {
  const parts = [
    "STATS " + String(stats.count),
    "total=" + String(stats.total),
    "mean=" + String(stats.mean),
    "median=" + String(stats.median),
    "max=" + String(stats.max),
    "min=" + String(stats.min),
    "units=" + String(stats.units),
    "reps=" + String(stats.reps),
  ];
  return parts.join(" ");
}

function applyStats(store, tokens) {
  const n = expectRange(tokens, 1, 2);
  let region = null;
  if (n === 2) {
    region = parseRegion(tokens[1]);
  }
  const stats = computeStats(store, region);
  return [renderStats(stats)];
}

module.exports = { integerMean, lowerMedian, computeStats, renderStats, applyStats };
