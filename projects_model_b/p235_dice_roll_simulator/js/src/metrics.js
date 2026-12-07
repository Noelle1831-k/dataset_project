"use strict";

function isqrt(value) {
  if (value < 0) {
    return 0;
  }
  let low = 0;
  let high = value + 1;
  while (low + 1 < high) {
    const mid = Math.floor((low + high) / 2);
    if (mid * mid <= value) {
      low = mid;
    } else {
      high = mid;
    }
  }
  return low;
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * pct) / 100);
  return values[index];
}

function computeStats(sums) {
  const values = sums.slice().sort((left, right) => left - right);
  const count = values.length;
  let total = 0;
  let squares = 0;
  for (const value of values) {
    total += value;
    squares += value * value;
  }
  const mean = Math.floor(total / count);
  let median = 0;
  if (count % 2 === 1) {
    median = values[Math.floor(count / 2)];
  } else {
    median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  const numerator = squares * count - total * total;
  const variance = Math.floor(numerator / (count * count));
  return {
    n: count,
    mean,
    median,
    min: values[0],
    max: values[values.length - 1],
    p25: percentile(values, 25),
    p75: percentile(values, 75),
    sd: isqrt(variance),
  };
}

function formatStats(stats) {
  return `STATS N=${stats.n} MEAN=${stats.mean} MEDIAN=${stats.median} MIN=${stats.min} ` +
    `MAX=${stats.max} P25=${stats.p25} P75=${stats.p75} SD=${stats.sd}`;
}

module.exports = { isqrt, percentile, computeStats, formatStats };
