"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function summarize(store, metric) {
  const values = [];
  for (const athlete of store.allRecords()) {
    values.push(storeModule.metricValue(athlete, metric));
  }
  const count = values.length;
  if (count === 0) {
    return {
      metric: parser.metricName(metric),
      count: 0,
      sum: 0,
      min: 0,
      max: 0,
      mean: 0,
      median: 0,
      above75: 0,
    };
  }
  let total = 0;
  let above = 0;
  for (const value of values) {
    total += value;
    if (value > 75) {
      above += 1;
    }
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return {
    metric: parser.metricName(metric),
    count,
    sum: total,
    min: ordered[0],
    max: ordered[ordered.length - 1],
    mean: Math.floor(total / count),
    median: ordered[Math.floor((count - 1) / 2)],
    above75: above,
  };
}

function formatStats(summary) {
  return `STATS metric=${summary.metric} count=${summary.count} sum=${summary.sum} ` +
    `min=${summary.min} max=${summary.max} mean=${summary.mean} ` +
    `median=${summary.median} above75=${summary.above75}`;
}

module.exports = { summarize, formatStats };
