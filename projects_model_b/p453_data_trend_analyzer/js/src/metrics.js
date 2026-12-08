// Exact integer statistical rollups and canonical report rendering.

const domain = require("./domain");

function signedDiv(numerator, denominator) {
  if (denominator <= 0) return 0;
  const magnitude = Math.floor(Math.abs(numerator) / denominator);
  return numerator >= 0 ? magnitude : -magnitude;
}

function percentile(values, percent) {
  const count = values.length;
  if (count === 0) return 0;
  let index = Math.floor((percent * count + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index >= count) index = count - 1;
  return values[index];
}

function evaluateMetrics(series) {
  const values = domain.valuesOf(series);
  const count = values.length;
  if (count === 0) return null;
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of values) total += value;
  const middle = Math.floor(count / 2);
  let median = ordered[middle];
  if (count % 2 === 0) {
    median = signedDiv(ordered[middle - 1] + ordered[middle], 2);
  }
  const first = series.points[0];
  const last = series.points[count - 1];
  return {
    id: series.ident,
    count,
    min: ordered[0],
    max: ordered[count - 1],
    mean: signedDiv(total, count),
    median,
    p25: percentile(ordered, 25),
    p75: percentile(ordered, 75),
    firstPeriod: first[0],
    firstValue: first[1],
    lastPeriod: last[0],
    lastValue: last[1],
    delta: last[1] - first[1],
  };
}

function renderReport(series) {
  const stats = evaluateMetrics(series);
  if (stats === null) return "ERR EMPTY";
  return `OK REPORT id=${stats.id} count=${stats.count} min=${stats.min} max=${stats.max} mean=${stats.mean} median=${stats.median} p25=${stats.p25} p75=${stats.p75} first=${stats.firstPeriod}:${stats.firstValue} last=${stats.lastPeriod}:${stats.lastValue} delta=${stats.delta}`;
}

module.exports = { signedDiv, percentile, evaluateMetrics, renderReport };
