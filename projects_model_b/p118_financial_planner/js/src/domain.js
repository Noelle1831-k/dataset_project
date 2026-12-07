"use strict";

const ACCOUNT_TYPES = ["checking", "savings", "credit", "investment"];
const ENTRY_KINDS = ["expense", "income"];
const STATUS_OPEN = "OPEN";
const STATUS_MET = "MET";
const MAX_CENTS = 100000000;
const MAX_DAY = 100000;

/** Domain-level failure carrying a stable code. */
class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

/** Account record builder. */
function makeAccount(accountId, name, kind, openedDay) {
  return { id: accountId, name, type: kind, open: openedDay };
}

/** Budget record builder. */
function makeBudget(category, limit) {
  return { cat: category, limit };
}

/** Ledger entry builder. */
function makeEntry(entryId, account, kind, category, amount, day) {
  return { id: entryId, acct: account, kind, cat: category, amt: amount, day };
}

/** Goal record builder with a zero starting balance. */
function makeGoal(goalId, name, target, deadline) {
  return { id: goalId, name, target, by: deadline, funded: 0 };
}

/** A goal is MET once funding reaches the target. */
function goalStatus(goal) {
  return goal.funded >= goal.target ? STATUS_MET : STATUS_OPEN;
}

/** Non-negative floor basis points. */
function utilBp(part, whole) {
  if (whole <= 0) {
    return 0;
  }
  return Math.floor((part * 10000) / whole);
}

/** Signed floor basis points computed on magnitudes. */
function signedBp(value, base) {
  if (base <= 0) {
    return 0;
  }
  const magnitude = Math.floor((Math.abs(value) * 10000) / base);
  return value < 0 ? -magnitude : magnitude;
}

/** Clamp a top-K request to the available row count. */
function clampTop(requested, available) {
  return requested < available ? requested : available;
}

module.exports = {
  ACCOUNT_TYPES,
  ENTRY_KINDS,
  STATUS_OPEN,
  STATUS_MET,
  MAX_CENTS,
  MAX_DAY,
  DomainError,
  makeAccount,
  makeBudget,
  makeEntry,
  makeGoal,
  goalStatus,
  utilBp,
  signedBp,
  clampTop,
};
