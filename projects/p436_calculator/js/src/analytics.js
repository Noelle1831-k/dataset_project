'use strict';

const { truncDiv } = require('./parser');

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid];
  }
  return truncDiv(values[mid - 1] + values[mid], 2);
}

function summary(store) {
  const items = store.items();
  const count = items.length;
  if (count === 0) {
    return { count: 0, sum: 0, min: 0, max: 0, mean: 0, median: 0 };
  }
  let total = 0;
  let low = items[0][1];
  let high = items[0][1];
  const values = [];
  for (const entry of items) {
    const value = entry[1];
    total += value;
    values.push(value);
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  values.sort((a, b) => a - b);
  const mean = truncDiv(total, count);
  return { count, sum: total, min: low, max: high, mean, median: medianOf(values) };
}

function formatStats(stats) {
  const parts = [
    'OK STATS',
    String(stats.count),
    String(stats.sum),
    String(stats.min),
    String(stats.max),
    String(stats.mean),
    String(stats.median),
  ];
  return parts.join(' ');
}

module.exports = { medianOf, summary, formatStats };
