"use strict";

function computeRangeStats(expenses, lo, hi) {
  let count = 0;
  let total = 0;
  let loSeen = 0;
  let hiSeen = 0;
  for (let i = 0; i < expenses.length; i++) {
    const exp = expenses[i];
    if (!exp.active) {
      continue;
    }
    if (exp.cents >= lo && exp.cents <= hi) {
      if (count === 0) {
        loSeen = exp.cents;
        hiSeen = exp.cents;
      } else {
        if (exp.cents < loSeen) {
          loSeen = exp.cents;
        }
        if (exp.cents > hiSeen) {
          hiSeen = exp.cents;
        }
      }
      count += 1;
      total += exp.cents;
    }
  }
  return { count, total, loSeen, hiSeen };
}

function computeSummaryStats(expenses) {
  const vals = expenses.filter((e) => e.active).map((e) => e.cents);
  const n = vals.length;
  if (n === 0) {
    return undefined;
  }
  vals.sort((a, b) => a - b);
  let total = 0;
  for (let i = 0; i < n; i++) {
    total += vals[i];
  }
  const mean = Math.floor(total / n);
  const mid = Math.floor(n / 2);
  let median = 0;
  if (n % 2 === 1) {
    median = vals[mid];
  } else {
    median = Math.floor((vals[mid - 1] + vals[mid]) / 2);
  }
  const threshold = mean * 2;
  let outliers = 0;
  let idx = 0;
  while (idx < n) {
    if (vals[idx] > threshold) {
      outliers += 1;
    }
    idx += 1;
  }
  return { n, total, mean, median, outliers };
}

function rankTopCategories(catTotals, k) {
  const entries = [];
  for (const cat of Object.keys(catTotals)) {
    const spent = catTotals[cat];
    if (spent > 0) {
      entries.push({ cat, spent });
    }
  }
  if (entries.length === 0) {
    return [];
  }
  entries.sort((a, b) => {
    if (a.spent !== b.spent) {
      return a.spent > b.spent ? -1 : 1;
    }
    return a.cat < b.cat ? -1 : a.cat > b.cat ? 1 : 0;
  });
  const limit = k < entries.length ? k : entries.length;
  return entries.slice(0, limit);
}

module.exports = { computeRangeStats, computeSummaryStats, rankTopCategories };
