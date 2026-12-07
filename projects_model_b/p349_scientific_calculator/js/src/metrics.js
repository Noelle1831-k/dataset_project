// Statistical rollups and canonical REPORT rendering.
const { truncDiv } = require("./domain");

class MetricsError extends Error {
  constructor(code) {
    super(code);
    this.name = "MetricsError";
    this.code = code;
  }
}

function meanOf(values) {
  let total = 0;
  for (let index = 0; index < values.length; index += 1) total += values[index];
  return truncDiv(total, values.length);
}

function compareNumbers(left, right) { return left - right; }

function medianOf(values) {
  const ordered = values.slice().sort(compareNumbers);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return ordered[middle];
  return truncDiv(ordered[middle - 1] + ordered[middle], 2);
}

function buildReport(records) {
  if (records.length === 0) throw new MetricsError("EMPTY");
  const values = records.map((calc) => calc.value);
  const mean = meanOf(values);
  const median = medianOf(values);
  const minimum = Math.min(...values);
  const maximum = Math.max(...values);
  return {
    count: values.length, mean, median,
    min: minimum, max: maximum, spread: maximum - minimum,
  };
}

function renderReport(report) {
  return `OK REPORT count=${report.count} mean=${report.mean} ` +
    `median=${report.median} min=${report.min} max=${report.max} ` +
    `spread=${report.spread}`;
}

module.exports = { MetricsError, meanOf, medianOf, buildReport, renderReport };
