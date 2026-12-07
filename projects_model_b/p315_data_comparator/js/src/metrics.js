"use strict";

const { orderedIds } = require("./domain");

function floorDiv(numerator, denominator) {
  if (numerator >= 0) return Math.floor(numerator / denominator);
  return -Math.floor((-numerator + denominator - 1) / denominator);
}

function medianInt(values) {
  const count = values.length;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return values[middle];
  return floorDiv(values[middle - 1] + values[middle], 2);
}

function columnStats(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (const value of ordered) total += value;
  const median = medianInt(ordered);
  const deviations = ordered.map((value) => Math.abs(value - median));
  deviations.sort((left, right) => left - right);
  const mad = medianInt(deviations);
  let outliers = 0;
  for (const value of ordered) {
    if (Math.abs(value - median) > 2 * mad) outliers += 1;
  }
  const quotient = floorDiv(total, count);
  const remainder = total - quotient * count;
  const meanMilli = quotient * 1000 + floorDiv(remainder * 1000, count);
  let medianMilli;
  if (count % 2 === 1) {
    medianMilli = median * 1000;
  } else {
    medianMilli = floorDiv((ordered[count / 2 - 1] + ordered[count / 2]) * 1000, 2);
  }
  return { low: ordered[0], high: ordered[count - 1], meanMilli, medianMilli, mad, outliers };
}

function evaluateMetrics(dataset) {
  const lines = [`REPORT ${dataset.ident} rows=${Object.keys(dataset.rows).length} cols=${dataset.ncols}`];
  if (Object.keys(dataset.rows).length === 0) return lines;
  for (let index = 0; index < dataset.ncols; index += 1) {
    const values = orderedIds(dataset).map((rowId) => dataset.rows[rowId][index]);
    const stats = columnStats(values);
    lines.push(`COL ${index + 1} min=${stats.low} max=${stats.high} mean_milli=${stats.meanMilli} ` +
      `median_milli=${stats.medianMilli} mad=${stats.mad} outliers=${stats.outliers}`);
  }
  return lines;
}

module.exports = { floorDiv, medianInt, columnStats, evaluateMetrics };
