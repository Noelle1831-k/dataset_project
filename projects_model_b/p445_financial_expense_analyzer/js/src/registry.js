"use strict";
// Indexed entity repository with budget lookup and aggregate counters.

function createRegistry() {
  const expenses = new Map();
  const budgets = new Map();

  function add(expense) {
    expenses.set(expense.ident, expense);
  }

  function find(ident) {
    return expenses.get(ident) || null;
  }

  function remove(ident) {
    const expense = expenses.get(ident);
    expenses.delete(ident);
    return expense || null;
  }

  function restore(expense) {
    expenses.set(expense.ident, expense);
  }

  function update(ident, amount, day) {
    const expense = expenses.get(ident);
    if (expense) {
      expense.amount = amount;
      expense.day = day;
    }
    return expense || null;
  }

  function setBudget(category, limitCents) {
    budgets.set(category, limitCents);
  }

  function dropBudget(category) {
    budgets.delete(category);
  }

  function budget(category) {
    return budgets.has(category) ? budgets.get(category) : null;
  }

  function names() {
    const union = new Set(budgets.keys());
    for (const expense of expenses.values()) {
      union.add(expense.category);
    }
    return Array.from(union).sort();
  }

  function categoryTotal(category) {
    let total = 0;
    for (const expense of expenses.values()) {
      if (expense.category === category) {
        total += expense.amount;
      }
    }
    return total;
  }

  function categoryCount(category) {
    let count = 0;
    for (const expense of expenses.values()) {
      if (expense.category === category) {
        count += 1;
      }
    }
    return count;
  }

  function size() {
    return expenses.size;
  }

  return {
    expenses,
    budgets,
    add,
    find,
    remove,
    restore,
    update,
    setBudget,
    dropBudget,
    budget,
    names,
    categoryTotal,
    categoryCount,
    size,
  };
}

module.exports = { createRegistry };
