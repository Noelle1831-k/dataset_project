"use strict";

const { countBelow } = require("./search");

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const count = values.length;
  let index = Math.floor((count * 90) / 100);
  if (index >= count) {
    index = count - 1;
  }
  return values[index];
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const count = values.length;
  const half = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[half];
  }
  return Math.floor((values[half - 1] + values[half]) / 2);
}

function evaluateMetrics(drivers) {
  const totals = drivers.map((driver) => driver.total).sort((a, b) => a - b);
  const count = totals.length;
  let runs = 0;
  let total = 0;
  let spins = 0;
  for (const driver of drivers) {
    runs += driver.runs;
    total += driver.total;
    spins += driver.spins;
  }
  const mean = count > 0 ? Math.floor(total / count) : 0;
  return {
    drivers: count,
    runs,
    total,
    mean,
    median: medianOf(totals),
    p90: percentile90(totals),
    outliers: countBelow(drivers, Math.floor(mean / 2)),
    spins,
  };
}

function renderStats(drivers) {
  const stats = evaluateMetrics(drivers);
  return "STATS drivers=" + stats.drivers + " runs=" + stats.runs + " total=" + stats.total +
    " mean=" + stats.mean + " median=" + stats.median + " p90=" + stats.p90 +
    " outliers=" + stats.outliers + " spins=" + stats.spins;
}

module.exports = { percentile90, medianOf, evaluateMetrics, renderStats };
