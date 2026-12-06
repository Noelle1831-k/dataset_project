"use strict";

class Expense {
  constructor(id, category, amount, day) {
    this.id = id;
    this.category = category;
    this.amount = amount;
    this.day = day;
  }

  copy() {
    return new Expense(this.id, this.category, this.amount, this.day);
  }
}

class Store {
  constructor() {
    this.expenses = new Map();
    this.budgets = new Map();
  }

  contains(id) {
    return this.expenses.has(id);
  }

  get(id) {
    const value = this.expenses.get(id);
    return value === undefined ? null : value;
  }

  add(expense) {
    this.expenses.set(expense.id, expense);
  }

  remove(id) {
    return this.expenses.delete(id);
  }

  replace(expense) {
    this.expenses.set(expense.id, expense);
  }

  allExpenses() {
    return Array.from(this.expenses.values());
  }

  setBudget(category, limit) {
    this.budgets.set(category, limit);
  }

  hasBudget(category) {
    return this.budgets.has(category);
  }

  getBudget(category) {
    const value = this.budgets.get(category);
    return value === undefined ? -1 : value;
  }

  removeBudget(category) {
    this.budgets.delete(category);
  }
}

module.exports = { Expense, Store };
