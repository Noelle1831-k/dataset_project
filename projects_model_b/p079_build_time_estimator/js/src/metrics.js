"use strict";

const domain = require("./domain");

function percentileNearestRank(sortedValues, percent) {
  const count = sortedValues.length;
  const rank = Math.floor((percent * count + 99) / 100);
  let index = rank - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= count) {
    index = count - 1;
  }
  return sortedValues[index];
}

function calculate(projects) {
  const totals = projects.map((project) => domain.estimate(project).total).sort((a, b) => a - b);
  const count = totals.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0, slow: 0 };
  }
  const total = totals.reduce((sum, value) => sum + value, 0);
  const median = totals[Math.floor((count - 1) / 2)];
  const p90 = percentileNearestRank(totals, 90);
  let slow = 0;
  for (const value of totals) {
    if (domain.statusFor(value) === "SLOW") {
      slow += 1;
    }
  }
  return { count, total, mean: Math.floor(total / count), median, p90, slow };
}

function reportLines(projects) {
  const stats = calculate(projects);
  return [
    `OK REPORT count=${stats.count} total=${stats.total} mean=${stats.mean} ` +
    `median=${stats.median} p90=${stats.p90} slow=${stats.slow}`,
  ];
}

module.exports = { percentileNearestRank, calculate, reportLines };
