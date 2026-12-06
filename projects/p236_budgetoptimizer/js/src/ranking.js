"use strict";

function rankExpenses(entries) {
  const ordered = entries.slice().sort((a, b) => {
    if (a.cents !== b.cents) {
      return b.cents - a.cents;
    }
    if (a.id !== b.id) {
      return a.id < b.id ? -1 : 1;
    }
    return 0;
  });
  return ordered;
}

function greedyCut(entries, target) {
  const pool = rankExpenses(entries);
  const chosen = [];
  let acc = 0;
  let idx = 0;
  while (idx < pool.length) {
    const cand = pool[idx];
    idx += 1;
    if (cand.cents <= 0) {
      continue;
    }
    chosen.push(cand);
    acc += cand.cents;
    if (acc >= target) {
      break;
    }
  }
  if (acc < target) {
    let maxCut = 0;
    for (const entry of pool) {
      maxCut += entry.cents;
    }
    return [null, maxCut];
  }
  return [chosen, acc];
}

function topCategories(totals, n) {
  const items = Array.from(totals.entries());
  items.sort((a, b) => {
    if (a[1] !== b[1]) {
      return b[1] - a[1];
    }
    return a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0;
  });
  return items.slice(0, n);
}

module.exports = { rankExpenses, greedyCut, topCategories };
