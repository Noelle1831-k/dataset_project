// Indexed repository with budgets, counters, and snapshot serialization.
"use strict";

const { UNSET_BUDGET, cloneExpenses, cloneBudgets } = require("./domain");
const { CommandError } = require("./lexer");

function createRegistry() {
  let expenses = {};
  let budgets = {};
  let revision = 0;

  function activeCount() {
    return Object.keys(expenses).length;
  }

  function contains(expenseId) {
    return Object.prototype.hasOwnProperty.call(expenses, expenseId);
  }

  function add(expense) {
    expenses[expense.expenseId] = expense;
  }

  function requireExpense(expenseId) {
    if (!contains(expenseId)) {
      throw new CommandError("NOT_FOUND");
    }
    return expenses[expenseId];
  }

  function remove(expenseId) {
    const record = requireExpense(expenseId);
    delete expenses[expenseId];
    return record;
  }

  function setBudget(category, limitCents) {
    budgets[category] = limitCents;
  }

  function budgetFor(category) {
    return Object.prototype.hasOwnProperty.call(budgets, category)
      ? budgets[category] : UNSET_BUDGET;
  }

  function spendFor(scope) {
    return activeItems()
      .filter((item) => scope === "*" || item.category === scope)
      .reduce((total, item) => total + item.amountCents, 0);
  }

  function activeItems() {
    return Object.keys(expenses).sort().map((key) => expenses[key]);
  }

  function categoryNames() {
    const names = new Set(Object.keys(budgets));
    for (const item of activeItems()) {
      names.add(item.category);
    }
    return Array.from(names).sort();
  }

  function snapshot() {
    return { expenses: cloneExpenses(expenses), budgets: cloneBudgets(budgets), revision };
  }

  function restore(state) {
    expenses = cloneExpenses(state.expenses);
    budgets = cloneBudgets(state.budgets);
    revision = state.revision;
  }

  function bumpRevision() {
    revision += 1;
    return revision;
  }

  return {
    activeCount, contains, add, requireExpense, remove, setBudget, budgetFor,
    spendFor, activeItems, categoryNames, snapshot, restore, bumpRevision,
    get revision() { return revision; },
  };
}

module.exports = { createRegistry };
