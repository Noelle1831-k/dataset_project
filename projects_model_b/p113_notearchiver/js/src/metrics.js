"use strict";

function mean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const data = values.slice().sort((a, b) => a - b);
  const size = data.length;
  if (size % 2 === 1) {
    return data[(size - 1) / 2];
  }
  return Math.floor((data[size / 2 - 1] + data[size / 2]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const data = values.slice().sort((a, b) => a - b);
  const index = Math.floor((data.length - 1) * pct / 100);
  return data[index];
}

function evaluateMetrics(notes) {
  const words = notes.map((note) => note.words);
  return {
    count: words.length,
    mean: mean(words),
    median: median(words),
    p90: percentile(words, 90),
  };
}

function renderHeader(label, pairs) {
  if (pairs.length === 0) {
    return label;
  }
  const parts = pairs.map((pair) => String(pair[0]) + "=" + String(pair[1]));
  return label + " " + parts.join(" ");
}

module.exports = { evaluateMetrics, mean, median, percentile, renderHeader };
