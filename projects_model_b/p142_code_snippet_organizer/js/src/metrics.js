"use strict";

// Integer-only statistical rollups for the REPORT command.
function meanOf(values) {
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  const count = values.length;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function p90Of(values) {
  let index = Math.floor((9 * values.length + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  return values[index];
}

// A score below 75% of the mean signals a weak snippet.
function countOutliers(values, mean) {
  let outliers = 0;
  for (let index = 0; index < values.length; index += 1) {
    if (values[index] * 4 < mean * 3) {
      outliers += 1;
    }
  }
  return outliers;
}

function evaluateMetrics(scores) {
  const values = scores.slice().sort((left, right) => left - right);
  const stats = { count: values.length, mean: 0, median: 0, p90: 0, outliers: 0 };
  if (values.length === 0) {
    return stats;
  }
  stats.mean = meanOf(values);
  stats.median = medianOf(values);
  stats.p90 = p90Of(values);
  stats.outliers = countOutliers(values, stats.mean);
  return stats;
}

function renderReport(store) {
  const records = store.records();
  const stats = evaluateMetrics(records.map((row) => row.score));
  const pairs = store.langPairs();
  const summary =
    "REPORT count=" +
    stats.count +
    " langs=" +
    pairs.length +
    " mean=" +
    stats.mean +
    " median=" +
    stats.median +
    " p90=" +
    stats.p90 +
    " outliers=" +
    stats.outliers;
  if (pairs.length === 0) {
    return [summary, "LANGS"];
  }
  const rendered = pairs.map((pair) => pair[0] + "=" + pair[1]).join(" ");
  return [summary, "LANGS " + rendered];
}

module.exports = { meanOf, medianOf, p90Of, countOutliers, evaluateMetrics, renderReport };
