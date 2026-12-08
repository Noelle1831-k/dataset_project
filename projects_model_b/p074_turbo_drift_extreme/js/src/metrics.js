"use strict";

function percentile(sortedValues, basis) {
  if (sortedValues.length === 0) return 0;
  const index = Math.floor(((sortedValues.length - 1) * basis) / 100);
  return sortedValues[index];
}

function evaluateMetrics(drivers) {
  const scores = drivers.map((driver) => driver.best).sort((a, b) => a - b);
  const count = drivers.length;
  const runs = drivers.reduce((sum, driver) => sum + driver.runs, 0);
  if (count === 0) {
    return { drivers: 0, runs: 0, mean: 0, median: 0, p90: 0, max: 0 };
  }
  const total = scores.reduce((sum, value) => sum + value, 0);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? scores[middle]
    : Math.floor((scores[middle - 1] + scores[middle]) / 2);
  return {
    drivers: count,
    runs,
    mean: Math.floor(total / count),
    median,
    p90: percentile(scores, 90),
    max: scores[scores.length - 1],
  };
}

function renderStats(stats) {
  return "OK STATS drivers=" + stats.drivers + " runs=" + stats.runs +
    " mean=" + stats.mean + " median=" + stats.median +
    " p90=" + stats.p90 + " max=" + stats.max;
}

function formatItem(driver) {
  return "ITEM " + driver.ident + " " + driver.best + " " + driver.car;
}

function formatRank(position, driver) {
  return "RANK " + position + " " + driver.ident + " " + driver.best + " " + driver.car;
}

module.exports = { percentile, evaluateMetrics, renderStats, formatItem, formatRank };
