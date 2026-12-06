"use strict";

const query = require("./query");

function categoryReport(store, category) {
  const items = query.categoryExpenses(store, category);
  if (items.length === 0) {
    return { count: 0, total: 0, mean: 0, max: 0, min: 0, over: 0 };
  }
  let total = 0;
  let high = items[0].amount;
  let low = items[0].amount;
  for (const item of items) {
    const amount = item.amount;
    total += amount;
    if (amount > high) {
      high = amount;
    }
    if (amount < low) {
      low = amount;
    }
  }
  const mean = Math.floor(total / items.length);
  let over = 0;
  if (store.hasBudget(category) && total > store.budgetOf(category)) {
    over = 1;
  }
  return { count: items.length, total, mean, max: high, min: low, over };
}

function formatReport(category, report) {
  return (
    "REPORT " + category +
    " count=" + report.count +
    " total=" + report.total +
    " mean=" + report.mean +
    " max=" + report.max +
    " min=" + report.min +
    " over=" + report.over
  );
}

function overallStats(store) {
  const items = Array.from(store.expenses.values());
  const count = items.length;
  if (count === 0) {
    return "STATS count=0 total=0 mean=0 median=0 cats=0 topcat=- topcat_total=0";
  }
  let total = 0;
  const totals = new Map();
  const amounts = [];
  for (const item of items) {
    const amount = item.amount;
    total += amount;
    amounts.push(amount);
    if (totals.has(item.cat)) {
      totals.set(item.cat, totals.get(item.cat) + amount);
    } else {
      totals.set(item.cat, amount);
    }
  }
  amounts.sort((left, right) => left - right);
  const median = amounts[Math.floor((count - 1) / 2)];
  const mean = Math.floor(total / count);
  let bestCat = "-";
  let bestTotal = -1;
  const names = Array.from(totals.keys()).sort();
  for (const name of names) {
    const catTotal = totals.get(name);
    if (catTotal > bestTotal) {
      bestTotal = catTotal;
      bestCat = name;
    }
  }
  return (
    "STATS count=" + count +
    " total=" + total +
    " mean=" + mean +
    " median=" + median +
    " cats=" + totals.size +
    " topcat=" + bestCat +
    " topcat_total=" + bestTotal
  );
}

module.exports = { categoryReport, formatReport, overallStats };
