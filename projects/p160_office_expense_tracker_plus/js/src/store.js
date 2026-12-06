"use strict";

const MAX_EXPENSES = 1000;
const MAX_BUDGETS = 64;

class Store {
  constructor() {
    this.expenses = new Map();
    this.budgets = new Map();
  }

  count() {
    return this.expenses.size;
  }

  get(expenseId) {
    return this.expenses.get(expenseId);
  }

  has(expenseId) {
    return this.expenses.has(expenseId);
  }

  insert(expense) {
    this.expenses.set(expense.id, expense);
  }

  remove(expenseId) {
    this.expenses.delete(expenseId);
  }

  categoryItems(category) {
    const items = [];
    for (const expense of this.expenses.values()) {
      if (expense.cat === category) {
        items.push(expense);
      }
    }
    return items;
  }

  setBudget(category, limit) {
    this.budgets.set(category, limit);
  }

  dropBudget(category) {
    this.budgets.delete(category);
  }

  budgetOf(category) {
    return this.budgets.get(category);
  }

  hasBudget(category) {
    return this.budgets.has(category);
  }
}

module.exports = { Store, MAX_EXPENSES, MAX_BUDGETS };
