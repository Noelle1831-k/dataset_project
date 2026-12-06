"use strict";

function totalOf(entries, kind) {
  let total = 0;
  for (let i = 0; i < entries.length; i += 1) {
    if (entries[i].kind === kind) {
      total += entries[i].amount;
    }
  }
  return total;
}

function expenseAmounts(entries) {
  const values = [];
  for (let i = 0; i < entries.length; i += 1) {
    if (entries[i].kind === "exp") {
      values.push(entries[i].amount);
    }
  }
  values.sort((a, b) => a - b);
  return values;
}

function meanExpense(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianExpense(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return values[Math.floor(n / 2)];
  }
  return values[n / 2 - 1];
}

function budgetStatus(expense, limit) {
  if (limit === 0) {
    return "unset";
  }
  if (expense > limit) {
    return "over";
  }
  return "ok";
}

function statsLines(entries, limit, bestCategory) {
  const income = totalOf(entries, "inc");
  const expense = totalOf(entries, "exp");
  const values = expenseAmounts(entries);
  const lines = [];
  lines.push("S income " + income);
  lines.push("S expense " + expense);
  lines.push("S net " + (income - expense));
  lines.push("S count " + entries.length);
  lines.push("S avg " + meanExpense(values));
  lines.push("S median " + medianExpense(values));
  lines.push("S limit " + limit);
  lines.push("S status " + budgetStatus(expense, limit));
  lines.push("S topcat " + bestCategory[0] + " " + bestCategory[1]);
  return lines;
}

function balanceLine(entries, limit) {
  const income = totalOf(entries, "inc");
  const expense = totalOf(entries, "exp");
  const net = income - expense;
  let remaining = 0;
  if (limit !== 0) {
    remaining = limit - expense;
  }
  return "BAL " + net + " " + limit + " " + remaining + " " + budgetStatus(expense, limit);
}

module.exports = { totalOf, expenseAmounts, meanExpense, medianExpense, budgetStatus, statsLines, balanceLine };
