"use strict";
// Integer aggregate analytics: budget report and descriptive stats.

const ranking = require("./ranking");

function report(store) {
  const cats = store.knownCategories();
  const lines = ["REPORT " + cats.length];
  let totalSpent = 0;
  let totalLimit = 0;
  let overCount = 0;
  for (const cat of cats) {
    const [spent] = store.categoryTotal(cat);
    totalSpent += spent;
    const limit = store.getBudget(cat);
    if (limit === null) {
      lines.push("REPORT " + cat + " " + spent + " - - - NONE");
      continue;
    }
    totalLimit += limit;
    const remaining = limit - spent;
    let pct = 0;
    if (limit > 0) {
      pct = Math.floor((spent * 10000) / limit);
    }
    let state = "OK";
    if (spent > limit) {
      state = "OVER";
      overCount += 1;
    } else if (spent < limit) {
      state = "UNDER";
    }
    lines.push("REPORT " + cat + " " + spent + " " + limit + " " + remaining + " " + pct + " " + state);
  }
  lines.push("TOTAL " + totalSpent + " " + totalLimit + " " + overCount);
  return lines;
}

function stats(store) {
  const values = ranking.rankAmounts(store.allItems().map((exp) => exp.amount));
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  let mean = 0;
  let median = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    median = values[(count - 1) >> 1];
  }
  let overCount = 0;
  for (const cat of store.budgets.keys()) {
    const limit = store.getBudget(cat);
    const [spent] = store.categoryTotal(cat);
    if (spent > limit) {
      overCount += 1;
    }
  }
  const maximum = count > 0 ? values[count - 1] : 0;
  const minimum = count > 0 ? values[0] : 0;
  const line = "STATS count=" + count + " total=" + total + " mean=" + mean +
    " median=" + median + " max=" + maximum + " min=" + minimum +
    " over=" + overCount + " cats=" + store.categories.size;
  return [line];
}

module.exports = { report, stats };
