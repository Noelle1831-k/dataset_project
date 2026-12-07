"use strict";
// Predicate filters, global top-K and category leaderboard scans.

function compareExpense(left, right) {
  if (left.amount !== right.amount) {
    return right.amount - left.amount;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function categoryExpenses(registry, category) {
  const selected = [];
  for (const expense of registry.expenses.values()) {
    if (expense.category === category) {
      selected.push(expense);
    }
  }
  selected.sort(compareExpense);
  return selected;
}

function rankedExpenses(registry, limit) {
  const pool = Array.from(registry.expenses.values());
  pool.sort(compareExpense);
  return pool.slice(0, limit);
}

function categoryRanks(registry, display = 3) {
  const rows = [];
  for (const name of registry.names()) {
    rows.push({ name, spent: registry.categoryTotal(name) });
  }
  rows.sort((left, right) => {
    if (left.spent !== right.spent) {
      return right.spent - left.spent;
    }
    return left.name < right.name ? -1 : (left.name > right.name ? 1 : 0);
  });
  return rows.slice(0, display);
}

function topTotal(expenses) {
  let total = 0;
  for (const expense of expenses) {
    total += expense.amount;
  }
  return total;
}

module.exports = {
  categoryExpenses,
  rankedExpenses,
  categoryRanks,
  topTotal,
};
