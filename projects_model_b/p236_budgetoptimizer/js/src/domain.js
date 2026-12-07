"use strict";

const STATUS_UNDER = "under";
const STATUS_EXACT = "exact";
const STATUS_OVER = "over";

const MAX_BUDGET = 10000000000;
const MAX_EXPENSE = 10000000000;
const MAX_INCOME = 100000000000;
const DAY_MIN = 1;
const DAY_MAX = 31;
const ADVICE_LIMIT = 5;

function utilBp(spent, budget) {
  if (budget <= 0) {
    return spent === 0 ? 0 : 10000;
  }
  return Math.floor((spent * 10000) / budget);
}

function statusOf(spent, budget) {
  if (spent > budget) {
    return STATUS_OVER;
  }
  if (spent === budget) {
    return STATUS_EXACT;
  }
  return STATUS_UNDER;
}

function overspendOf(spent, budget) {
  const gap = spent - budget;
  return gap > 0 ? gap : 0;
}

function remainingOf(spent, budget) {
  const gap = budget - spent;
  return gap > 0 ? gap : 0;
}

function makeCategory(name, budget) {
  return { name, budget, spent: 0, count: 0 };
}

function snapshotOf(category) {
  return [category.name, category.budget, category.spent, category.count];
}

function restoreCategory(snapshot) {
  return {
    name: snapshot[0],
    budget: snapshot[1],
    spent: snapshot[2],
    count: snapshot[3],
  };
}

module.exports = {
  STATUS_UNDER,
  STATUS_EXACT,
  STATUS_OVER,
  MAX_BUDGET,
  MAX_EXPENSE,
  MAX_INCOME,
  DAY_MIN,
  DAY_MAX,
  ADVICE_LIMIT,
  utilBp,
  statusOf,
  overspendOf,
  remainingOf,
  makeCategory,
  snapshotOf,
  restoreCategory,
};
