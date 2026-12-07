"use strict";

const store = require("./store");

function meanScore(cases) {
  const count = cases.length;
  if (count === 0) {
    return 0;
  }
  let total = 0;
  for (const holder of cases) {
    total += store.scoreOf(holder);
  }
  return Math.floor(total / count);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function overBudgetCount(st) {
  let count = 0;
  const sids = Array.from(st.suites.keys()).sort();
  for (const sid of sids) {
    const budget = store.suiteBudget(st, sid);
    const used = store.foldDurations(st, sid);
    if (used > budget) {
      count += 1;
    }
  }
  return count;
}

function cmdStats(st, hist, toks) {
  if (toks.length > 1) {
    return ["ERR ARG"];
  }
  const cases = Array.from(st.cases.values());
  const durations = cases.map((holder) => holder.duration);
  let totalDuration = 0;
  for (const value of durations) {
    totalDuration += value;
  }
  const line =
    "STATS cases=" +
    cases.length +
    " suites=" +
    store.suiteCount(st) +
    " total_duration=" +
    totalDuration +
    " mean_score=" +
    meanScore(cases) +
    " p50_duration=" +
    lowerMedian(durations) +
    " over_budget=" +
    overBudgetCount(st);
  return [line];
}

module.exports = { meanScore, lowerMedian, overBudgetCount, cmdStats };
