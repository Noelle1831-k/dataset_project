"use strict";

const UNDER = "UNDER";
const NEAR = "NEAR";
const OVER = "OVER";
const UNDER_CEIL = 8000;
const NEAR_CEIL = 10000;
const OUTLIER_FLOOR = 15000;

function createBudget(ident, category, limit) {
  return { id: ident, category, limit, spent: 0, active: true };
}

function usageBp(budget) {
  return Math.floor((budget.spent * 10000) / budget.limit);
}

function statusFor(bp) {
  if (bp < UNDER_CEIL) {
    return UNDER;
  }
  if (bp <= NEAR_CEIL) {
    return NEAR;
  }
  return OVER;
}

function classify(budget) {
  const bp = usageBp(budget);
  return { bp, state: statusFor(bp) };
}

function formatRow(budget) {
  const { bp, state } = classify(budget);
  return `ROW id=${budget.id} cat=${budget.category} limit=${budget.limit} ` +
    `spent=${budget.spent} usage_bp=${bp} status=${state}`;
}

function cloneBudget(budget) {
  return { ...budget };
}

module.exports = {
  UNDER,
  NEAR,
  OVER,
  OUTLIER_FLOOR,
  createBudget,
  usageBp,
  statusFor,
  classify,
  formatRow,
  cloneBudget,
};
