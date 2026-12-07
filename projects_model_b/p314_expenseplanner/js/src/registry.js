"use strict";

function createRegistry() {
  const expenses = new Map();
  const budgets = new Map();
  let revision = 0;

  function get(ident) {
    return expenses.get(ident);
  }

  function put(expense) {
    expenses.set(expense.ident, expense);
    revision += 1;
    return expense;
  }

  function drop(ident) {
    const old = expenses.get(ident);
    if (old !== undefined) {
      expenses.delete(ident);
      revision += 1;
    }
    return old;
  }

  function budgetFor(period) {
    return budgets.has(period) ? budgets.get(period) : null;
  }

  function setBudget(period, limit) {
    budgets.set(period, limit);
    revision += 1;
  }

  function clearBudget(period) {
    budgets.delete(period);
    revision += 1;
  }

  function periodRows(period) {
    const rows = [];
    for (const expense of expenses.values()) {
      if (expense.period === period) {
        rows.push(expense);
      }
    }
    return rows.sort((left, right) => left.ident - right.ident);
  }

  function totals() {
    return { expenses: expenses.size, budgets: budgets.size, revision };
  }

  return { get, put, drop, budgetFor, setBudget, clearBudget, periodRows, totals };
}

module.exports = { createRegistry };
