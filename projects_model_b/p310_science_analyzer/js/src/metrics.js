"use strict";

function truncDiv(total, count) {
  const magnitude = Math.floor(Math.abs(total) / count);
  return total < 0 ? -magnitude : magnitude;
}

function percentile(values, percent) {
  return values[Math.floor(((values.length - 1) * percent) / 100)];
}

function computeStats(items) {
  const values = items.map((item) => item.value).sort((left, right) => left - right);
  const count = values.length;
  let total = 0;
  for (const value of values) total += value;
  const p25 = percentile(values, 25);
  const median = percentile(values, 50);
  const p75 = percentile(values, 75);
  const iqr = p75 - p25;
  let outliers = 0;
  for (const value of values) {
    if (2 * value < 2 * p25 - 3 * iqr || 2 * value > 2 * p75 + 3 * iqr) outliers += 1;
  }
  return {
    n: count, sum: total, min: values[0], max: values[count - 1],
    mean: truncDiv(total, count), median, p25, p75, iqr, outliers
  };
}

function renderReport(items, group) {
  const stats = computeStats(items);
  return "OK REPORT group=" + group + " n=" + stats.n + " sum=" + stats.sum +
    " min=" + stats.min + " max=" + stats.max + " mean=" + stats.mean +
    " median=" + stats.median + " p25=" + stats.p25 + " p75=" + stats.p75 +
    " iqr=" + stats.iqr + " outliers=" + stats.outliers;
}

function renderFilter(items) {
  const lines = ["OK FILTER count=" + items.length];
  for (const item of items) {
    lines.push("ROW id=" + item.sampleId + " group=" + item.group + " value=" + item.value +
      " weight=" + item.weight + " score=" + item.score);
  }
  return lines.join("\n");
}

function renderLeaderboard(items) {
  const lines = ["OK LEADERBOARD count=" + items.length];
  let position = 1;
  for (const item of items) {
    lines.push("RANK pos=" + position + " id=" + item.sampleId + " score=" + item.score +
      " value=" + item.value + " weight=" + item.weight);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { truncDiv, computeStats, renderReport, renderFilter, renderLeaderboard };
