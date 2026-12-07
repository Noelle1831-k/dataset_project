"use strict";

const { truncDiv } = require("./lexer");

function medianSorted(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const middle = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[middle];
  }
  return truncDiv(values[middle - 1] + values[middle], 2);
}

function percentileSorted(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((percent * (values.length - 1)) / 100);
  return values[index];
}

function summarize(dataset) {
  const values = Array.from(dataset.rows.values(), (observation) => observation.value);
  values.sort((left, right) => left - right);
  const n = values.length;
  if (n === 0) {
    return {
      rows: 0, sum: 0, mean: 0, median: 0, p25: 0,
      p75: 0, min: 0, max: 0, outliers: 0,
    };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const center = medianSorted(values);
  const deviations = values.map((value) => Math.abs(value - center));
  deviations.sort((left, right) => left - right);
  const mad = medianSorted(deviations);
  let outliers = 0;
  for (const value of values) {
    if (Math.abs(value - center) > 2 * mad) {
      outliers += 1;
    }
  }
  return {
    rows: n,
    sum: total,
    mean: truncDiv(total, n),
    median: center,
    p25: percentileSorted(values, 25),
    p75: percentileSorted(values, 75),
    min: values[0],
    max: values[n - 1],
    outliers,
  };
}

function formatReport(datasetId, stats) {
  return `REPORT ${datasetId} rows=${stats.rows} sum=${stats.sum} mean=${stats.mean} median=${stats.median} p25=${stats.p25} p75=${stats.p75} min=${stats.min} max=${stats.max} outliers=${stats.outliers}`;
}

function formatFilter(matches) {
  let total = 0;
  for (const observation of matches) {
    total += observation.value;
  }
  const lines = [`FILTER ${matches.length} ${total}`];
  for (const observation of matches) {
    lines.push(`${observation.key} ${observation.value} ${observation.tag}`);
  }
  return lines;
}

function computeSpread(stats) {
  return stats.max - stats.min;
}

module.exports = {
  medianSorted,
  percentileSorted,
  summarize,
  formatReport,
  formatFilter,
  computeSpread,
};
