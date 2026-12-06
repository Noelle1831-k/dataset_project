"use strict";

const { truncDiv } = require("./parser");
const { collectMetric } = require("./store");

function emptyStats() {
  return { n: 0, sum: 0, min: 0, max: 0, mean: 0, median: 0, mad: 0, span: 0, scale: 1 };
}

function describe(store, metric) {
  const items = collectMetric(store, metric);
  const count = items.length;
  if (count === 0) {
    return emptyStats();
  }
  let total = 0;
  let low = items[0].value;
  let high = low;
  for (let i = 0; i < count; i += 1) {
    const value = items[i].value;
    total += value;
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  const mean = truncDiv(total, count);
  const values = items.map((item) => item.value).sort((a, b) => a - b);
  const median = values[Math.floor((count - 1) / 2)];
  const devs = values.map((value) => (value >= mean ? value - mean : mean - value));
  devs.sort((a, b) => a - b);
  const mad = devs[Math.floor((count - 1) / 2)];
  const scale = mad > 1 ? mad : 1;
  return { n: count, sum: total, min: low, max: high, mean, median, mad, span: high - low, scale };
}

function formatStats(stats) {
  return `STATS ${stats.n} ${stats.sum} ${stats.min} ${stats.max} ${stats.mean} ${stats.median} ${stats.mad} ${stats.span}`;
}

function deviation(value, mean) {
  const delta = value - mean;
  return delta < 0 ? -delta : delta;
}

function scoreBp(dev, scale) {
  const divisor = scale > 0 ? scale : 1;
  return truncDiv(dev * 10000, divisor);
}

module.exports = { emptyStats, describe, formatStats, deviation, scoreBp };
