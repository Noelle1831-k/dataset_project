"use strict";

const { uniqueCount } = require("./search");

function floorDiv(numerator, denominator) {
  return Math.floor(numerator / denominator);
}

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) return 0;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return ordered[middle];
  return floorDiv(ordered[middle - 1] + ordered[middle], 2);
}

function calculateColumn(values) {
  if (values.length === 0) return { total: 0, low: 0, high: 0, middle: 0 };
  return {
    total: values.reduce((total, value) => total + value, 0),
    low: Math.min(...values),
    high: Math.max(...values),
    middle: median(values),
  };
}

function evaluateMetrics(dataset) {
  const lines = [`OK REPORT ${dataset.id} rows=${dataset.rows.length} unique=${uniqueCount(dataset.rows)}`];
  dataset.columns.forEach((name, index) => {
    const values = dataset.rows.map((row) => row[index]);
    const stats = calculateColumn(values);
    lines.push(`COL ${name} sum=${stats.total} min=${stats.low} max=${stats.high} median=${stats.middle}`);
  });
  return lines;
}

function renderReport(dataset) {
  return evaluateMetrics(dataset);
}

module.exports = { floorDiv, median, calculateColumn, evaluateMetrics, renderReport };
