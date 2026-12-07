"use strict";

const domain = require("./domain");

function medianValue(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function nearestRank(values, tenths) {
  if (values.length === 0) {
    return 0;
  }
  const rank = Math.floor((tenths * values.length + 9) / 10);
  return values[rank - 1];
}

function categoryTotals(rows) {
  const totals = {};
  for (const row of rows) {
    const prior = totals[row.category] || { amount: 0, count: 0 };
    totals[row.category] = { amount: prior.amount + row.amount, count: prior.count + 1 };
  }
  return totals;
}

function evaluateMetrics(registry, period) {
  const rows = registry.periodRows(period);
  const values = rows.map((row) => row.amount).sort((left, right) => left - right);
  const total = values.reduce((acc, value) => acc + value, 0);
  const essential = rows.reduce((acc, row) => acc + (row.essential === 1 ? row.amount : 0), 0);
  const limit = registry.budgetFor(period);
  const lines = [`REPORT ${period}`, `TOTAL ${total}`, `COUNT ${rows.length}`];
  lines.push(`ESSENTIAL ${essential}`);
  lines.push(`BUDGET ${limit === null ? "NONE" : limit}`);
  const utilization = domain.utilizationBps(total, limit);
  lines.push(`UTIL_BPS ${utilization === null ? "NONE" : utilization}`);
  const variance = limit === null ? null : limit - total;
  lines.push(`VARIANCE ${variance === null ? "NONE" : variance}`);
  lines.push(`STATUS ${domain.budgetStatus(total, limit)}`);
  lines.push(`MEDIAN ${medianValue(values)}`);
  lines.push(`P90 ${nearestRank(values, 9)}`);
  const overage = limit === null ? 0 : Math.max(0, total - limit);
  lines.push(`OVERAGE ${overage}`);
  const totals = categoryTotals(rows);
  const names = Object.keys(totals).sort();
  let top = null;
  for (const name of names) {
    if (top === null || totals[name].amount > totals[top].amount) {
      top = name;
    }
  }
  lines.push(top === null ? "TOP NONE" : `TOP ${top} ${totals[top].amount}`);
  for (const name of names) {
    lines.push(`CAT ${name} ${totals[name].amount} ${totals[name].count}`);
  }
  return lines;
}

module.exports = { medianValue, nearestRank, categoryTotals, evaluateMetrics };
