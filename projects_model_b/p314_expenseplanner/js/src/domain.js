"use strict";

const STATUS_UNDER = "UNDER";
const STATUS_AT = "AT";
const STATUS_OVER = "OVER";
const STATUS_NO_BUDGET = "NO_BUDGET";
const SORT_KEYS = ["id", "amount", "day"];

function makeExpense(ident, period, category, amount, day, essential) {
  return { ident, period, category, amount, day, essential };
}

function invariantsHold(expense) {
  return expense.ident >= 1
    && expense.amount >= 0
    && expense.day >= 1
    && expense.day <= 31
    && (expense.essential === 0 || expense.essential === 1)
    && expense.category === expense.category.toLowerCase();
}

function rowLine(expense) {
  return `ROW ${expense.ident} ${expense.category} ${expense.amount} ${expense.day} ${expense.essential}`;
}

function budgetStatus(total, limit) {
  if (limit === null) {
    return STATUS_NO_BUDGET;
  }
  if (total < limit) {
    return STATUS_UNDER;
  }
  if (total === limit) {
    return STATUS_AT;
  }
  return STATUS_OVER;
}

function utilizationBps(total, limit) {
  if (limit === null) {
    return null;
  }
  if (limit === 0) {
    return total === 0 ? 0 : 10000;
  }
  return Math.floor((total * 10000) / limit);
}

module.exports = {
  STATUS_UNDER,
  STATUS_AT,
  STATUS_OVER,
  STATUS_NO_BUDGET,
  SORT_KEYS,
  makeExpense,
  invariantsHold,
  rowLine,
  budgetStatus,
  utilizationBps,
};
