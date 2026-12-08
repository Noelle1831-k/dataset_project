"use strict";

const { recordArea } = require("./domain");

function calculateMetrics(records, resizedCount) {
  const sizes = records.map((record) => recordArea(record)).sort((a, b) => a - b);
  const count = sizes.length;
  if (count === 0) {
    return { count: 0, resized: resizedCount, total: 0, mean: 0,
      median: 0, p90: 0, outliers: 0 };
  }
  let total = 0;
  for (const value of sizes) {
    total += value;
  }
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? sizes[middle]
    : Math.floor((sizes[middle - 1] + sizes[middle]) / 2);
  const rank = Math.floor((9 * count + 9) / 10);
  const p90 = sizes[rank - 1];
  let outliers = 0;
  for (const value of sizes) {
    if (value > mean * 2) {
      outliers += 1;
    }
  }
  return { count, resized: resizedCount, total, mean, median, p90, outliers };
}

function renderReport(records, resizedCount) {
  const data = calculateMetrics(records, resizedCount);
  return "OK REPORT count=" + data.count + " resized=" + data.resized +
    " total=" + data.total + " mean=" + data.mean + " median=" + data.median +
    " p90=" + data.p90 + " outliers=" + data.outliers;
}

module.exports = { calculateMetrics, renderReport };
