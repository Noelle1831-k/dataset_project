"use strict";

const ESSENTIAL = 1;
const OPTIONAL = 0;
const STATUS_UNSET = "UNSET";
const STATUS_UNDER = "UNDER";
const STATUS_EXACT = "EXACT";
const STATUS_OVER = "OVER";

function createExpense(recordId, category, amount, essential) {
  if (essential !== ESSENTIAL && essential !== OPTIONAL) {
    throw new Error("invalid essential flag");
  }
  return { recordId, category, amount, essential };
}

function cloneExpense(item) {
  return createExpense(item.recordId, item.category, item.amount, item.essential);
}

function isValidEssential(flag) {
  return flag === ESSENTIAL || flag === OPTIONAL;
}

function budgetStatus(total, budget) {
  if (budget <= 0) {
    return STATUS_UNSET;
  }
  if (total > budget) {
    return STATUS_OVER;
  }
  if (total === budget) {
    return STATUS_EXACT;
  }
  return STATUS_UNDER;
}

module.exports = {
  ESSENTIAL,
  OPTIONAL,
  STATUS_UNSET,
  STATUS_UNDER,
  STATUS_EXACT,
  STATUS_OVER,
  createExpense,
  cloneExpense,
  isValidEssential,
  budgetStatus,
};
