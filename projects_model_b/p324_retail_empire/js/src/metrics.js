"use strict";

const { netProfit, stockUnits } = require("./domain");

function renderStore(store) {
  return `STORE ${store.sid} REGION=${store.region} NET=${netProfit(store)} ` +
    `CASH=${store.cash} REVENUE=${store.revenue} UNITS=${store.units} ` +
    `DAYS=${store.days} STOCK=${stockUnits(store)}`;
}

function renderTotal(reg) {
  const agg = reg.totals();
  return `TOTAL COUNT=${agg.count} NET=${agg.net} REVENUE=${agg.revenue} ` +
    `UNITS=${agg.units} STOCK=${agg.stock}`;
}

function evaluateMetrics(reg) {
  const values = reg.ordered().map((store) => netProfit(store));
  values.sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, top: 0, outliers: 0 };
  }
  let sum = 0;
  for (const value of values) sum += value;
  const mean = Math.floor(sum / count);
  let median = values[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  const p90 = values[Math.floor((count - 1) * 9 / 10)];
  const top = values[count - 1];
  let outliers = 0;
  for (const value of values) {
    if (median > 0 && value > median * 2) outliers += 1;
  }
  return { count, mean, median, p90, top, outliers };
}

function renderStats(reg) {
  const stats = evaluateMetrics(reg);
  if (stats.count === 0) return "STATS COUNT=0";
  return `STATS COUNT=${stats.count} MEAN_NET=${stats.mean} ` +
    `MEDIAN_NET=${stats.median} P90_NET=${stats.p90} ` +
    `TOP_NET=${stats.top} OUTLIERS=${stats.outliers}`;
}

module.exports = { renderStore, renderTotal, evaluateMetrics, renderStats };
