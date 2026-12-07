"use strict";

function compareIdent(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function createRepository() {
  const expenses = new Map();
  const budgets = new Map();

  function hasExpense(ident) {
    return expenses.has(ident);
  }

  function addExpense(expense) {
    if (expenses.has(expense.ident)) {
      throw new Error(expense.ident);
    }
    expenses.set(expense.ident, expense);
  }

  function replaceExpense(expense) {
    expenses.set(expense.ident, expense);
  }

  function deleteExpense(ident) {
    expenses.delete(ident);
  }

  function getExpense(ident) {
    return expenses.get(ident);
  }

  function setBudget(category, limit) {
    budgets.set(category, limit);
  }

  function clearBudget(category) {
    budgets.delete(category);
  }

  function budgetLimit(category) {
    return budgets.has(category) ? budgets.get(category) : -1;
  }

  function count() {
    return expenses.size;
  }

  function totalSpend() {
    let total = 0;
    for (const expense of expenses.values()) {
      total += expense.amount;
    }
    return total;
  }

  function spendFor(category) {
    let total = 0;
    for (const expense of expenses.values()) {
      if (expense.category === category) {
        total += expense.amount;
      }
    }
    return total;
  }

  function orderedExpenses() {
    return Array.from(expenses.values()).sort(compareIdent);
  }

  function categoryNames() {
    const names = new Set(budgets.keys());
    for (const expense of expenses.values()) {
      names.add(expense.category);
    }
    return Array.from(names).sort();
  }

  function spendMap() {
    const totals = {};
    for (const expense of expenses.values()) {
      const current = totals[expense.category] || 0;
      totals[expense.category] = current + expense.amount;
    }
    return totals;
  }

  function budgetTotal() {
    let total = 0;
    for (const limit of budgets.values()) {
      total += limit;
    }
    return total;
  }

  return {
    hasExpense,
    addExpense,
    replaceExpense,
    deleteExpense,
    getExpense,
    setBudget,
    clearBudget,
    budgetLimit,
    count,
    totalSpend,
    spendFor,
    orderedExpenses,
    categoryNames,
    spendMap,
    budgetTotal,
  };
}

module.exports = { createRepository, compareIdent };
