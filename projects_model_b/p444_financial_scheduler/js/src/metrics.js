"use strict";
// Cash-flow projection, ratio policy and fixed seven-line report formatting.

const domain = require("./domain");
const lexer = require("./lexer");

const REPORT_KEYS = ["month", "horizon", "budget"];
const BUDGET_MAX = 1000000000000;
const RATIO_TIGHT = 9000;

function parseReport(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!REPORT_KEYS.includes(key)) return { code: "E_SYNTAX", args: null };
  }
  if (lexer.missingKeys(pairs, REPORT_KEYS).length > 0) {
    return { code: "E_ARG", args: null };
  }
  const args = { month: 0, horizon: 0, budget: 0 };
  for (const key of REPORT_KEYS) {
    const decoded = lexer.decodeInt(pairs[key]);
    if (decoded.code !== "OK") return { code: decoded.code, args: null };
    args[key] = decoded.value;
  }
  if (args.month < 1 || args.month > 12) return { code: "E_RANGE", args: null };
  if (args.horizon < 1 || args.horizon > 31) return { code: "E_RANGE", args: null };
  if (args.budget < 0 || args.budget > BUDGET_MAX) return { code: "E_RANGE", args: null };
  return { code: "OK", args };
}

function totalOf(entries, kind) {
  let total = 0;
  for (const entry of entries) {
    if (entry.kind === kind) total += entry.amount;
  }
  return total;
}

function findShortfall(due, horizon, budget) {
  let balance = budget;
  for (let day = 1; day <= horizon; day += 1) {
    for (const entry of due) {
      if (entry.day === day && entry.kind === domain.KIND_INCOME) balance += entry.amount;
    }
    for (const entry of due) {
      if (entry.day === day && entry.kind === domain.KIND_EXPENSE) {
        balance -= entry.amount;
        if (balance < 0) return day;
      }
    }
  }
  return 0;
}

function project(registry, month, horizon, budget) {
  const scoped = registry.entries().filter(
    (entry) => entry.status === domain.STATUS_ACTIVE && domain.inMonthScope(entry, month));
  const due = scoped.filter((entry) => entry.day <= horizon);
  const income = totalOf(due, domain.KIND_INCOME);
  const expense = totalOf(due, domain.KIND_EXPENSE);
  let ratio = 0;
  if (income > 0) ratio = Math.floor((expense * 10000) / income);
  else if (expense > 0) ratio = 10000;
  const shortfall = findShortfall(due, horizon, budget);
  let alert = "SAFE";
  if (shortfall > 0) alert = "CRITICAL";
  else if (ratio >= RATIO_TIGHT) alert = "TIGHT";
  return {
    income, expense, net: income - expense, ratio,
    count: due.length, shortfall, alert,
  };
}

function renderReport(result) {
  return [
    "INCOME " + result.income,
    "EXPENSE " + result.expense,
    "NET " + result.net,
    "RATIO " + result.ratio,
    "COUNT " + result.count,
    "SHORTFALL " + result.shortfall,
    "ALERT " + result.alert,
  ];
}

module.exports = { REPORT_KEYS, RATIO_TIGHT, parseReport, project, renderReport };
