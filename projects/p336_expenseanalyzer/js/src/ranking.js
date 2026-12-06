"use strict";

function expenseRows(entries) {
  const picked = [];
  for (let i = 0; i < entries.length; i += 1) {
    if (entries[i].kind === "exp") {
      picked.push(entries[i]);
    }
  }
  return picked;
}

function rankExpenses(entries) {
  const rows = expenseRows(entries);
  rows.sort((a, b) => {
    if (a.amount !== b.amount) {
      return b.amount - a.amount;
    }
    return a.eid - b.eid;
  });
  return rows;
}

function topK(entries, k) {
  const rows = rankExpenses(entries);
  const lines = [];
  let used = 0;
  let index = 0;
  while (index < rows.length && used < k) {
    const item = rows[index];
    used += 1;
    lines.push("T " + used + " " + item.eid + " " + item.category + " " + item.amount);
    index += 1;
  }
  lines.push("END " + used);
  return lines;
}

function bestCategory(entries) {
  const totals = {};
  for (let i = 0; i < entries.length; i += 1) {
    const item = entries[i];
    if (item.kind !== "exp") {
      continue;
    }
    if (!(item.category in totals)) {
      totals[item.category] = 0;
    }
    totals[item.category] += item.amount;
  }
  const names = Object.keys(totals).sort();
  let best = null;
  let bestSum = 0;
  for (let i = 0; i < names.length; i += 1) {
    const value = totals[names[i]];
    if (best === null || value > bestSum) {
      best = names[i];
      bestSum = value;
    }
  }
  if (best === null) {
    return ["-", 0];
  }
  return [best, bestSum];
}

module.exports = { expenseRows, rankExpenses, topK, bestCategory };
