"use strict";

function matchesDay(expense, low, high) {
  const day = expense.day;
  return day >= low && day <= high;
}

function compareDayId(left, right) {
  if (left.day !== right.day) {
    return left.day - right.day;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rangeScan(store, low, high) {
  const matches = [];
  const items = Array.from(store.expenses.values());
  let index = 0;
  while (index < items.length) {
    const expense = items[index];
    if (matchesDay(expense, low, high)) {
      matches.push(expense);
    }
    index += 1;
  }
  matches.sort(compareDayId);
  return matches;
}

function countInRange(store, low, high) {
  let total = 0;
  for (const expense of store.expenses.values()) {
    if (matchesDay(expense, low, high)) {
      total += 1;
    }
  }
  return total;
}

function categoryExpenses(store, category) {
  const matches = [];
  for (const expense of store.expenses.values()) {
    if (expense.cat !== category) {
      continue;
    }
    matches.push(expense);
  }
  matches.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  return matches;
}

function idsInOrder(store) {
  return Array.from(store.expenses.keys()).sort();
}

module.exports = {
  matchesDay,
  compareDayId,
  rangeScan,
  countInRange,
  categoryExpenses,
  idsInOrder,
};
