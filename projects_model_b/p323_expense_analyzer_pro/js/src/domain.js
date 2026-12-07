"use strict";
// Domain entities, status vocabulary and invariant helpers.

const AMOUNT_MAX = 100000000;
const ID_MIN = 1;
const ID_MAX = 999999;
const DAY_MIN = 1;
const DAY_MAX = 31;
const K_MAX = 64;
const HORIZON_MIN = 1;
const HORIZON_MAX = 365;
const MAX_RECORDS = 512;
const MAX_CATS = 64;
const MAX_JOURNAL = 96;

const STATUS = { UNDER: "UNDER", EXACT: "EXACT", OVER: "OVER", NOBUDGET: "NOBUDGET" };
const ALERT_WARN_BPS = 7500;
const ALERT_CRIT_BPS = 9000;

function createExpense(rid, category, cents, day) {
  return { rid, category, cents, day };
}

function cloneExpense(rec) {
  return { rid: rec.rid, category: rec.category, cents: rec.cents, day: rec.day };
}

function utilization(spent, budget) {
  if (budget <= 0) return 0;
  return Math.floor((spent * 10000) / budget);
}

function statusFor(spent, budget) {
  if (budget <= 0) return STATUS.NOBUDGET;
  if (spent > budget) return STATUS.OVER;
  if (spent === budget) return STATUS.EXACT;
  return STATUS.UNDER;
}

function alertLevel(utilBps) {
  if (utilBps >= ALERT_CRIT_BPS) return "CRITICAL";
  if (utilBps >= ALERT_WARN_BPS) return "WARN";
  return undefined;
}

function defaultScope() {
  return { category: undefined, dayMin: DAY_MIN, dayMax: DAY_MAX,
    minCents: 0, maxCents: AMOUNT_MAX, horizon: 30 };
}

function inScope(rec, scope) {
  if (scope.category !== undefined && rec.category !== scope.category) return false;
  if (rec.day < scope.dayMin || rec.day > scope.dayMax) return false;
  return rec.cents >= scope.minCents && rec.cents <= scope.maxCents;
}

module.exports = { AMOUNT_MAX, ID_MIN, ID_MAX, DAY_MIN, DAY_MAX, K_MAX, HORIZON_MIN,
  HORIZON_MAX, MAX_RECORDS, MAX_CATS, MAX_JOURNAL, STATUS, ALERT_WARN_BPS, ALERT_CRIT_BPS,
  createExpense, cloneExpense, utilization, statusFor, alertLevel, defaultScope, inScope };
