"use strict";

// Aggregate statistics, budget variance and spend forecasting.

const { spendByCategory } = require("./query");

function medianAmount(store) {
  const amounts = [];
  for (const record of store.items.values()) {
    amounts.push(record.amount);
  }
  amounts.sort((left, right) => left - right);
  const size = amounts.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return amounts[middle];
  }
  return Math.floor((amounts[middle - 1] + amounts[middle]) / 2);
}

function distinctDates(store) {
  const seen = new Set();
  for (const record of store.items.values()) {
    seen.add(record.date);
  }
  return seen.size;
}

function budgetStatus(store, category, total) {
  if (!store.hasBudget(category)) {
    return "UNSET";
  }
  const limit = store.budgetOf(category);
  if (total > limit) {
    return "OVER";
  }
  if (total === limit) {
    return "EXACT";
  }
  return "UNDER";
}

function topCategory(store) {
  const totals = spendByCategory(store);
  const names = Array.from(totals.keys()).sort();
  let best = null;
  let bestTotal = 0;
  for (const cat of names) {
    const total = totals.get(cat);
    if (best === null || total > bestTotal) {
      best = cat;
      bestTotal = total;
    }
  }
  if (best === null) {
    return ["-", 0];
  }
  return [best, bestTotal];
}

function meanAmount(store, grand) {
  const size = store.count();
  if (size === 0) {
    return 0;
  }
  return Math.floor(grand / size);
}

function cmdReport(store) {
  const totals = spendByCategory(store);
  let grand = 0;
  for (const total of totals.values()) {
    grand += total;
  }
  const names = store.categoryNames();
  const lines = ["REPORT " + String(names.length) + " " + String(grand)];
  for (const cat of names) {
    const total = totals.has(cat) ? totals.get(cat) : 0;
    const limit = store.budgetOf(cat);
    const variance = limit - total;
    const status = budgetStatus(store, cat, total);
    lines.push("C " + cat + " " + String(total) + " " + String(limit) + " " +
      String(variance) + " " + status);
  }
  lines.push("MEAN " + String(store.count()) + " " + String(meanAmount(store, grand)));
  lines.push("MEDIAN " + String(medianAmount(store)));
  const top = topCategory(store);
  lines.push("TOP " + top[0] + " " + String(top[1]));
  const dates = distinctDates(store);
  let projected = 0;
  if (dates > 0) {
    projected = Math.floor(grand * 30 / dates);
  }
  lines.push("FORECAST " + String(projected));
  return lines;
}

module.exports = {
  medianAmount,
  distinctDates,
  budgetStatus,
  topCategory,
  meanAmount,
  cmdReport,
};
