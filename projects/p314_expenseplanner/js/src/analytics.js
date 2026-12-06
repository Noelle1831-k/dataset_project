"use strict";

const { collect } = require("./query");

function medianAmount(expenses) {
  if (expenses.length === 0) {
    return 0;
  }
  const ordered = expenses.slice().sort((left, right) => {
    if (left.amount !== right.amount) {
      return left.amount - right.amount;
    }
    return left.id - right.id;
  });
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle].amount;
  }
  return Math.floor((ordered[middle - 1].amount + ordered[middle].amount) / 2);
}

function categoryTotals(expenses) {
  const totals = new Map();
  for (const expense of expenses) {
    if (!totals.has(expense.category)) {
      totals.set(expense.category, { total: 0, count: 0 });
    }
    const entry = totals.get(expense.category);
    entry.total += expense.amount;
    entry.count += 1;
  }
  return totals;
}

function runReport(store, command) {
  const expenses = collect(store, "ALL", command.start, command.end);
  const count = expenses.length;
  let total = 0;
  let maximum = 0;
  for (const expense of expenses) {
    total += expense.amount;
    if (expense.amount > maximum) {
      maximum = expense.amount;
    }
  }
  const average = count > 0 ? Math.floor(total / count) : 0;
  const median = medianAmount(expenses);
  const totals = categoryTotals(expenses);
  const categories = [];
  let overBudget = 0;
  for (const [category, entry] of totals.entries()) {
    const limit = store.getBudget(category);
    let status = "OK";
    if (limit >= 0 && entry.total > limit) {
      status = "OVER";
      overBudget += 1;
    }
    categories.push({ category, total: entry.total, count: entry.count,
      limit, status });
  }
  categories.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    if (left.category < right.category) {
      return -1;
    }
    if (left.category > right.category) {
      return 1;
    }
    return 0;
  });
  const lines = ["REPORT " + count + " " + total + " " + average + " " +
    median + " " + maximum + " " + overBudget + " " + categories.length];
  for (const item of categories) {
    lines.push("CAT " + item.category + " " + item.total + " " + item.count +
      " " + item.limit + " " + item.status);
  }
  return lines;
}

module.exports = { medianAmount, categoryTotals, runReport };
