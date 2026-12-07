"use strict";

// Ledger containers: expense records keyed by id, budgets keyed by name.

function newStore() {
  return { items: new Map(), budgets: new Map(), nextSeq: 0 };
}

function makeExpense(id, category, amount, day) {
  return { id, category, amount, day };
}

function getItem(store, id) {
  if (!store.items.has(id)) {
    return null;
  }
  return store.items.get(id);
}

function putItem(store, item) {
  store.items.set(item.id, item);
}

function dropItem(store, id) {
  if (!store.items.has(id)) {
    return null;
  }
  const old = store.items.get(id);
  store.items.delete(id);
  return old;
}

function itemCount(store) {
  return store.items.size;
}

function setBudget(store, category, cents) {
  let prev = 0;
  if (store.budgets.has(category)) {
    prev = store.budgets.get(category);
  }
  store.budgets.set(category, cents);
  return prev;
}

function getBudget(store, category) {
  if (store.budgets.has(category)) {
    return store.budgets.get(category);
  }
  return 0;
}

function categoryTotals(store) {
  const totals = new Map();
  for (const item of store.items.values()) {
    const cat = item.category;
    let cur = 0;
    if (totals.has(cat)) {
      cur = totals.get(cat);
    }
    totals.set(cat, cur + item.amount);
  }
  return totals;
}

function sortedItems(store) {
  const ids = Array.from(store.items.keys());
  ids.sort((a, b) => a - b);
  const out = [];
  for (const id of ids) {
    out.push(store.items.get(id));
  }
  return out;
}

function clearStore(store) {
  store.items.clear();
  store.budgets.clear();
  store.nextSeq = 0;
  return 0;
}

function maxDay(store) {
  let best = 0;
  for (const item of store.items.values()) {
    if (item.day > best) {
      best = item.day;
    }
  }
  return best;
}

module.exports = {
  newStore,
  makeExpense,
  getItem,
  putItem,
  dropItem,
  itemCount,
  setBudget,
  getBudget,
  categoryTotals,
  sortedItems,
  clearStore,
  maxDay,
};
