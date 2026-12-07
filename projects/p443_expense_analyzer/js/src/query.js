"use strict";

// Listing, filtering and range scans.
const storeLib = require("./store");

function allItems(store) {
  return storeLib.sortedItems(store);
}

function filterByCategory(store, category) {
  const out = [];
  for (const item of allItems(store)) {
    if (item.category === category) {
      out.push(item);
    }
  }
  return out;
}

function filterByDayRange(store, lo, hi) {
  const out = [];
  for (const item of allItems(store)) {
    if (item.day < lo) {
      continue;
    }
    if (item.day > hi) {
      continue;
    }
    out.push(item);
  }
  return out;
}

function filterMinAmount(store, floor) {
  const out = [];
  for (const item of allItems(store)) {
    if (item.amount >= floor) {
      out.push(item);
    }
  }
  return out;
}

function totalAmount(store) {
  let total = 0;
  for (const item of store.items.values()) {
    total += item.amount;
  }
  return total;
}

function categoryRows(store, totals) {
  const rows = [];
  for (const name of totals.keys()) {
    const spend = totals.get(name);
    const budget = storeLib.getBudget(store, name);
    rows.push({ name, spend, budget, delta: budget - spend });
  }
  for (const name of store.budgets.keys()) {
    if (totals.has(name)) {
      continue;
    }
    const budget = storeLib.getBudget(store, name);
    rows.push({ name, spend: 0, budget, delta: budget });
  }
  return rows;
}

function findItem(store, id) {
  return storeLib.getItem(store, id);
}

function countOverBudget(store, totals) {
  let over = 0;
  for (const name of totals.keys()) {
    if (totals.get(name) > storeLib.getBudget(store, name)) {
      over += 1;
    }
  }
  return over;
}

module.exports = {
  allItems,
  filterByCategory,
  filterByDayRange,
  filterMinAmount,
  totalAmount,
  categoryRows,
  findItem,
  countOverBudget,
};
