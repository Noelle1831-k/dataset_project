// Expense entities, status constants, and structural invariants.
"use strict";

const MIN_VALUE = 0;
const MAX_VALUE = 1000000000;
const UNSET_BUDGET = -1;

function createExpense(expenseId, category, amountCents, revision) {
  if (!isValidValue(amountCents)) {
    throw new RangeError("invalid amount");
  }
  return {
    expenseId,
    category,
    amountCents,
    revision,
    clone() {
      return createExpense(this.expenseId, this.category, this.amountCents, this.revision);
    },
  };
}

function isValidValue(value) {
  return Number.isSafeInteger(value) && value >= MIN_VALUE && value <= MAX_VALUE;
}

function isOverBudget(spendCents, limitCents) {
  return limitCents !== UNSET_BUDGET && spendCents > limitCents;
}

function budgetLabel(limitCents) {
  return limitCents === UNSET_BUDGET ? "NONE" : String(limitCents);
}

function cloneExpenses(expenses) {
  const copies = {};
  for (const key of Object.keys(expenses)) {
    copies[key] = expenses[key].clone();
  }
  return copies;
}

function cloneBudgets(budgets) {
  return Object.assign({}, budgets);
}

module.exports = {
  MIN_VALUE, MAX_VALUE, UNSET_BUDGET, createExpense, isValidValue,
  isOverBudget, budgetLabel, cloneExpenses, cloneBudgets,
};
