"use strict";

const { isDigits, parseBounded } = require("./parser");

function categoryTotals(state) {
  const totals = new Map();
  const counts = new Map();
  for (const expense of state.expenses.values()) {
    if (totals.has(expense.category)) {
      totals.set(expense.category, totals.get(expense.category) + expense.amount);
      counts.set(expense.category, counts.get(expense.category) + 1);
    } else {
      totals.set(expense.category, expense.amount);
      counts.set(expense.category, 1);
    }
  }
  const rows = [];
  for (const category of totals.keys()) {
    rows.push([category, totals.get(category), counts.get(category)]);
  }
  rows.sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0));
  return rows;
}

function reportRank(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  if (!isDigits(args[0])) {
    return ["ERR ARG"];
  }
  const limit = parseBounded(args[0], 1000);
  if (limit === null || limit === 0) {
    return ["ERR RANGE"];
  }
  const rows = categoryTotals(state);
  const shown = rows.length < limit ? rows.length : limit;
  const lines = [];
  let position = 0;
  while (position < shown) {
    const row = rows[position];
    lines.push("R " + (position + 1) + " " + row[0] + " " + row[1] + " " + row[2]);
    position += 1;
  }
  lines.push("END " + shown);
  return lines;
}

module.exports = { categoryTotals, reportRank };
