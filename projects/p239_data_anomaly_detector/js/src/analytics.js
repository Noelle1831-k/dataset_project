"use strict";

const { VALUE_MIN, VALUE_MAX } = require("./parser");
const { medianOf, percentileAt, rankScores, scoreOf, sortValues, truncDiv } = require("./ranking");

function sortedValueList(dataset) {
  return sortValues(dataset.values());
}

function computeStats(dataset) {
  const values = sortedValueList(dataset);
  const n = values.length;
  if (n === 0) {
    return [0, 0, 0, 0, 0, 0, 0, 0, 0];
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  const median = medianOf(values);
  const deviations = sortValues(values.map((value) => Math.abs(value - median)));
  const mad = medianOf(deviations);
  const mean = truncDiv(total, n);
  const p10 = percentileAt(values, 10);
  const p90 = percentileAt(values, 90);
  return [n, total, values[0], values[n - 1], mean, median, mad, p10, p90];
}

function deviationScores(dataset, alpha) {
  const values = sortedValueList(dataset);
  const median = medianOf(values);
  const deviations = sortValues(values.map((value) => Math.abs(value - median)));
  const mad = medianOf(deviations);
  const hits = [];
  const all = dataset.pairs();
  for (let i = 0; i < all.length; i += 1) {
    const ident = all[i][0];
    const value = all[i][1];
    const deviation = Math.abs(value - median);
    const score = scoreOf(deviation, mad);
    if (score >= alpha) {
      hits.push([ident, value, score]);
    }
  }
  return hits;
}

function detect(dataset, alpha, limit) {
  const hits = deviationScores(dataset, alpha);
  const shown = rankScores(hits, limit);
  return [hits.length, shown];
}

function formatStats(stats) {
  let text = "STATS";
  for (let i = 0; i < stats.length; i += 1) {
    text += " " + String(stats[i]);
  }
  return text;
}

function formatAnomaly(found, shown) {
  const lines = ["ANOM " + String(found) + " " + String(shown.length)];
  for (let i = 0; i < shown.length; i += 1) {
    lines.push(shown[i][0] + " " + String(shown[i][1]) + " " + String(shown[i][2]));
  }
  return lines;
}

function clampValue(value) {
  if (value < VALUE_MIN) {
    return VALUE_MIN;
  }
  if (value > VALUE_MAX) {
    return VALUE_MAX;
  }
  return value;
}

module.exports = {
  sortedValueList,
  computeStats,
  deviationScores,
  detect,
  formatStats,
  formatAnomaly,
  clampValue,
};
