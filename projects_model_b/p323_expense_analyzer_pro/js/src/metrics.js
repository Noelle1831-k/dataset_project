"use strict";
// Statistical rollups and canonical block formatters.
const domain = require("./domain");

function medianOf(sorted) {
  const count = sorted.length;
  if (count === 0) return 0;
  if (count % 2 === 1) return sorted[(count - 1) / 2];
  const left = sorted[count / 2 - 1];
  const right = sorted[count / 2];
  return Math.floor((left + right) / 2);
}

function percentileOf(sorted, pct) {
  if (sorted.length === 0) return 0;
  const index = Math.floor((pct * (sorted.length - 1)) / 100);
  return sorted[index];
}

function summarize(records) {
  const values = records.map((rec) => rec.cents).sort((a, b) => a - b);
  const result = { count: values.length, total: 0, avg: 0, median: 0, p90: 0,
    max: 0, min: 0, outliers: 0, threshold: 0 };
  if (values.length === 0) return result;
  let total = 0;
  for (const value of values) total += value;
  const avg = Math.floor(total / values.length);
  const threshold = avg * 2;
  let outliers = 0;
  for (const value of values) {
    if (value > threshold) outliers += 1;
  }
  result.total = total;
  result.avg = avg;
  result.median = medianOf(values);
  result.p90 = percentileOf(values, 90);
  result.min = values[0];
  result.max = values[values.length - 1];
  result.threshold = threshold;
  result.outliers = outliers;
  return result;
}

function renderReport(scope, summary, blocks, categories, rollup, basis, projected) {
  const label = scope.category === undefined ? "all" : "category=" + scope.category;
  const lines = ["REPORT scope=" + label + " count=" + summary.count + " total=" + summary.total +
    " avg=" + summary.avg + " median=" + summary.median + " p90=" + summary.p90 +
    " max=" + summary.max + " min=" + summary.min];
  lines.push("ROLLUP spend=" + rollup.spend + " budget=" + rollup.budget +
    " remaining=" + rollup.remaining + " util=" + rollup.util);
  for (const line of blocks) lines.push(line);
  lines.push("FORECAST horizon=" + scope.horizon + " basis_days=" + basis + " projected=" + projected);
  lines.push("OUTLIERS count=" + summary.outliers + " threshold=" + summary.threshold);
  lines.push("END categories=" + categories);
  return lines;
}

function renderLeaderboard(rows, k, total, categories) {
  const lines = ["LEADERBOARD k=" + k + " total=" + total + " categories=" + categories];
  for (const row of rows) {
    lines.push(row.rank + " name=" + row.name + " spent=" + row.cents + " share=" + row.share);
  }
  lines.push("END");
  return lines;
}

module.exports = { medianOf, percentileOf, summarize, renderReport, renderLeaderboard, utilization: domain.utilization };
