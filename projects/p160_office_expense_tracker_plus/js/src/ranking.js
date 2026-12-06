"use strict";

const MAX_TOP = 100;

function compareRank(left, right) {
  if (left.amount !== right.amount) {
    return right.amount - left.amount;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankAll(store) {
  const items = Array.from(store.expenses.values());
  items.sort(compareRank);
  return items;
}

function topExpenses(store, k) {
  if (k <= 0) {
    return [];
  }
  const ranked = rankAll(store);
  let limit = k;
  if (limit > ranked.length) {
    limit = ranked.length;
  }
  const selected = [];
  let index = 0;
  while (index < limit) {
    selected.push(ranked[index]);
    index += 1;
  }
  return selected;
}

function rankCategory(store, category) {
  const query = require("./query");
  const items = query.categoryExpenses(store, category);
  items.sort(compareRank);
  return items;
}

module.exports = { MAX_TOP, compareRank, rankAll, topExpenses, rankCategory };
