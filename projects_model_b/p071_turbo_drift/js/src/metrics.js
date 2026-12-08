"use strict";
function percentile(values, pct) {
  if (values.length === 0) return 0;
  return values[Math.floor(((values.length - 1) * pct) / 100)];
}
function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}
function evaluateMetrics(cars, runCount) {
  const values = cars.map((car) => car.best).sort((a, b) => a - b);
  let total = 0;
  for (const value of values) total += value;
  const alerts = cars.filter((car) => car.alert).length;
  const mean = values.length ? Math.floor(total / values.length) : 0;
  return { cars: cars.length, runs: runCount, best: values.length ? values[values.length - 1] : 0,
    total, mean, median: median(values), p90: percentile(values, 90), alerts };
}
function renderReport(stats) {
  return `REPORT cars=${stats.cars} runs=${stats.runs} best=${stats.best} total=${stats.total} ` +
    `mean=${stats.mean} median=${stats.median} p90=${stats.p90} alerts=${stats.alerts}`;
}
function renderRank(row) {
  return `RANK rank=${row.rank} car=${row.car} best=${row.best} total=${row.total} runs=${row.runs}`;
}
module.exports = { percentile, median, evaluateMetrics, renderReport, renderRank };
