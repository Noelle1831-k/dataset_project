"use strict";

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function calculate(registry, user) {
  const spends = [];
  for (const cat of user.budgets.keys()) {
    spends.push(user.spends.get(cat) || 0);
  }
  let total = 0;
  for (const value of spends) total += value;
  const totalLimit = registry.totalLimit(user);
  const target = Math.floor(user.income * user.savings / 10000);
  const utilization = totalLimit > 0
    ? Math.floor(total * 10000 / totalLimit) : (total > 0 ? 10000 : 0);
  const mean = spends.length > 0 ? Math.floor(total / spends.length) : 0;
  const median = percentile(spends, 50);
  const p95 = percentile(spends, 95);
  let over = 0;
  for (const cat of user.budgets.keys()) {
    if ((user.spends.get(cat) || 0) > user.budgets.get(cat)) over += 1;
  }
  const allocation = Math.floor(total * 10000 / user.income);
  let status = "HEALTHY";
  if (total > user.income) status = "DEFICIT";
  else if (allocation >= 9000) status = "CRITICAL";
  else if (allocation >= 7000) status = "WATCH";
  return {
    income: user.income, spent: total, remaining: user.income - total,
    target, utilization, mean, median, p95, over, status,
  };
}

function renderReport(uid, data) {
  return `REPORT id=${uid} income=${data.income} spent=${data.spent} ` +
    `remaining=${data.remaining} target=${data.target} util=${data.utilization} ` +
    `mean=${data.mean} median=${data.median} p95=${data.p95} ` +
    `over=${data.over} status=${data.status}`;
}

module.exports = { percentile, calculate, renderReport };
