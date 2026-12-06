"use strict";

function collectActiveCategories(store) {
  const entries = [];
  const keys = Object.keys(store.catTotals);
  for (let i = 0; i < keys.length; i++) {
    const cat = keys[i];
    const spent = store.catTotals[cat];
    if (spent > 0) {
      entries.push({ cat, spent });
    }
  }
  return entries;
}

function queryTopCategories(store, k) {
  const entries = collectActiveCategories(store);
  if (entries.length === 0) {
    return ["EMPTY"];
  }
  entries.sort((a, b) => {
    if (a.spent !== b.spent) {
      return a.spent > b.spent ? -1 : 1;
    }
    return a.cat < b.cat ? -1 : a.cat > b.cat ? 1 : 0;
  });
  const limit = k < entries.length ? k : entries.length;
  const lines = [];
  for (let i = 0; i < limit; i++) {
    lines.push(`TOP ${i + 1} ${entries[i].cat} ${entries[i].spent}`);
  }
  return lines;
}

function sortedCategoryNames(store) {
  const names = Object.keys(store.catTotals).filter((c) => store.catTotals[c] > 0);
  names.sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
  return names;
}

module.exports = { collectActiveCategories, queryTopCategories, sortedCategoryNames };
