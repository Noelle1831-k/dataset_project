"use strict";
// Domain entities, bounds and budget policy classification.

const AMOUNT_MAX = 1000000000;
const DAY_MIN = 1;
const DAY_MAX = 366;
const LIMIT_MAX = 1000000000;
const BPS = 10000;
const WATCH_BPS = 9000;

function createExpense(ident, category, amount, day) {
  if (!Number.isInteger(amount) || amount < 0 || amount > AMOUNT_MAX) {
    return { value: null, error: "ERR BAD_AMOUNT" };
  }
  if (!Number.isInteger(day) || day < DAY_MIN || day > DAY_MAX) {
    return { value: null, error: "ERR BAD_DAY" };
  }
  return { value: { ident, category, amount, day }, error: null };
}

function classifySpend(spent, limitCents) {
  if (limitCents === null || limitCents === undefined) {
    return { status: "UNBUDGETED", usedBps: 0 };
  }
  let usedBps = 0;
  if (limitCents === 0) {
    usedBps = spent === 0 ? 0 : BPS;
  } else {
    usedBps = Math.floor((spent * BPS) / limitCents);
  }
  if (spent > limitCents) {
    return { status: "OVER", usedBps };
  }
  if (usedBps >= WATCH_BPS) {
    return { status: "WATCH", usedBps };
  }
  return { status: "OK", usedBps };
}

function createSnapshot(action, fields = {}) {
  return {
    action,
    ident: fields.ident || "",
    category: fields.category || "",
    amount: fields.amount || 0,
    day: fields.day || 0,
    hadBudget: Boolean(fields.hadBudget),
    limitCents: fields.limitCents || 0,
  };
}

module.exports = {
  AMOUNT_MAX,
  LIMIT_MAX,
  createExpense,
  createSnapshot,
  classifySpend,
};
