"use strict";

function mean(values) {
  // Floor average over a non-empty integer sample.
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function median(values) {
  // Middle sample; even sizes average the two centre values.
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  // Nearest-rank percentile with integer-only rank arithmetic.
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  let rank = Math.floor((percent * size + 99) / 100);
  if (rank < 1) {
    rank = 1;
  }
  if (rank > size) {
    rank = size;
  }
  return ordered[rank - 1];
}

function outlierCount(values, avg) {
  // Anything beyond 150% of the mean, evaluated without float division.
  let flagged = 0;
  for (const value of values) {
    if (value * 100 > avg * 150) {
      flagged += 1;
    }
  }
  return flagged;
}

function summarize(results) {
  // Build the REPORT payload; empty tables yield null.
  if (results.length === 0) {
    return null;
  }
  const times = results.map((record) => record.time);
  const avg = mean(times);
  const p90 = percentile(times, 90);
  const p10 = percentile(times, 10);
  return {
    results: times.length,
    mean: avg,
    median: median(times),
    p90,
    spread: p90 - p10,
    outliers: outlierCount(times, avg),
  };
}

function renderStats(summary, rigCount) {
  return `STATS rigs=${rigCount} results=${summary.results} mean=${summary.mean} median=${summary.median} p90=${summary.p90} spread=${summary.spread} outliers=${summary.outliers}`;
}

module.exports = { mean, median, percentile, outlierCount, summarize, renderStats };
