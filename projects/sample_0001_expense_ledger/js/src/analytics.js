"use strict";

const { sortedCategoryNames } = require("./ranking");

function computeSummaryLines(store) {
  const lines = [`TOTAL ${store.totalCents} COUNT ${store.activeCount}`];
  const names = sortedCategoryNames(store);
  for (let i = 0; i < names.length; i++) {
    const cat = names[i];
    const spent = store.catTotals[cat];
    const bstr = store.budgets[cat] !== undefined ? String(store.budgets[cat]) : "NONE";
    lines.push(`CAT ${cat} ${spent} ${bstr}`);
  }
  return lines;
}

function computeStatsLines(store) {
  const vals = store.expenses.filter((e) => e.active).map((e) => e.cents);
  const n = vals.length;
  if (n === 0) {
    return ["EMPTY"];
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
  return [`STATS ${n} ${total} ${mean} ${median} ${outliers}`];
}

module.exports = { computeSummaryLines, computeStatsLines };
