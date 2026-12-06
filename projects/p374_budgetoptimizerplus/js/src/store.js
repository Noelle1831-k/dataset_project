"use strict";

class Expense {
  constructor(eid, category, amount, day) {
    this.eid = eid;
    this.category = category;
    this.amount = amount;
    this.day = day;
  }
}

class Goal {
  constructor(gid, target, monthly) {
    this.gid = gid;
    this.target = target;
    this.monthly = monthly;
    this.saved = 0;
  }
}

class State {
  constructor() {
    this.initialized = false;
    this.balance = 0;
    this.expenses = new Map();
    this.budgets = new Map();
    this.goals = new Map();
  }

  activate(balance) {
    this.initialized = true;
    this.balance = balance;
  }

  addExpense(expense) {
    this.expenses.set(expense.eid, expense);
  }

  getExpense(eid) {
    return this.expenses.get(eid);
  }

  dropExpense(eid) {
    const found = this.expenses.get(eid);
    this.expenses.delete(eid);
    return found;
  }

  addGoal(goal) {
    this.goals.set(goal.gid, goal);
  }

  getGoal(gid) {
    return this.goals.get(gid);
  }

  dropGoal(gid) {
    const found = this.goals.get(gid);
    this.goals.delete(gid);
    return found;
  }

  categorySpend(category) {
    let total = 0;
    for (const expense of this.expenses.values()) {
      if (expense.category === category) {
        total += expense.amount;
      }
    }
    return total;
  }

  categoryCount(category) {
    let count = 0;
    for (const expense of this.expenses.values()) {
      if (expense.category === category) {
        count += 1;
      }
    }
    return count;
  }

  totalSpend() {
    let total = 0;
    for (const expense of this.expenses.values()) {
      total += expense.amount;
    }
    return total;
  }

  remaining() {
    return this.balance - this.totalSpend();
  }
}

module.exports = { Expense, Goal, State };
