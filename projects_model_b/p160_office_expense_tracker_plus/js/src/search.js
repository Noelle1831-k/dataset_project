// Inclusive filtering, aggregate scans, and deterministic ranking.
"use strict";

const { UNSET_BUDGET } = require("./domain");

function inRange(item, minimum, maximum) {
  return item.amountCents >= minimum && item.amountCents <= maximum;
}

function filterItems(items, scope, minimum, maximum) {
  return items
    .filter((item) => (scope === "*" || item.category === scope) && inRange(item, minimum, maximum))
    .sort((left, right) => {
      if (left.amountCents !== right.amountCents) {
        return right.amountCents - left.amountCents;
      }
      return left.expenseId < right.expenseId ? -1 : left.expenseId > right.expenseId ? 1 : 0;
    });
}

function categoryTotals(items) {
  const totals = new Map();
  for (const item of items) {
    const current = totals.get(item.category);
    if (current === undefined) {
      totals.set(item.category, { total: item.amountCents, count: 1 });
    } else {
      current.total += item.amountCents;
      current.count += 1;
    }
  }
  return totals;
}

function rankedCategories(items, limit) {
  const totals = categoryTotals(items);
  const rows = Array.from(totals.entries()).map(([name, value]) => [name, value.total, value.count]);
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function categoryRows(registry) {
  return registry.categoryNames().map((name) => {
    const spend = registry.spendFor(name);
    const budget = registry.budgetFor(name);
    const over = budget !== UNSET_BUDGET && spend > budget ? 1 : 0;
    return [name, spend, budget, over];
  });
}

module.exports = { inRange, filterItems, categoryTotals, rankedCategories, categoryRows };
