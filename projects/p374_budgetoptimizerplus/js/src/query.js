"use strict";

const { validCategory } = require("./parser");

function sortedExpenses(state, category) {
  const items = [];
  for (const expense of state.expenses.values()) {
    if (category !== undefined && expense.category !== category) {
      continue;
    }
    items.push(expense);
  }
  items.sort((a, b) => a.day - b.day || a.eid - b.eid);
  return items;
}

function reportList(state, args) {
  if (args.length > 1) {
    return ["ERR ARGS"];
  }
  let category;
  if (args.length === 1) {
    if (!validCategory(args[0])) {
      return ["ERR ARG"];
    }
    category = args[0];
  }
  const items = sortedExpenses(state, category);
  const lines = [];
  let total = 0;
  for (const expense of items) {
    lines.push("E " + expense.eid + " " + expense.category + " " + expense.amount + " " + expense.day);
    total += expense.amount;
  }
  lines.push("TOTAL " + items.length + " " + total);
  return lines;
}

function countInRange(state, lowDay, highDay) {
  let count = 0;
  for (const expense of state.expenses.values()) {
    if (expense.day < lowDay) {
      continue;
    }
    if (expense.day > highDay) {
      continue;
    }
    count += 1;
  }
  return count;
}

module.exports = { sortedExpenses, reportList, countInRange };
