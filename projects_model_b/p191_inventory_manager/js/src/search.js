"use strict";

const { itemValue } = require("./domain");
const { serviceScore } = require("./metrics");

function compareSku(left, right) {
  if (left.sku < right.sku) {
    return -1;
  }
  if (left.sku > right.sku) {
    return 1;
  }
  return 0;
}

function filterItems(registry, minStock, maxStock, sortKey, top) {
  const matches = registry.sortedItems().filter(
    (item) => item.stock >= minStock && item.stock <= maxStock
  );
  if (sortKey === "stock") {
    matches.sort((a, b) => (b.stock - a.stock) || compareSku(a, b));
  } else if (sortKey === "value") {
    matches.sort((a, b) => (itemValue(b) - itemValue(a)) || compareSku(a, b));
  } else {
    matches.sort(compareSku);
  }
  return matches.slice(0, top);
}

function leaderboard(registry, top) {
  const ranked = registry.sortedItems().map((item) => ({
    score: serviceScore(item),
    sold: item.sold,
    sku: item.sku,
    item,
  }));
  ranked.sort((a, b) => {
    if (b.score !== a.score) {
      return b.score - a.score;
    }
    if (b.sold !== a.sold) {
      return b.sold - a.sold;
    }
    return a.sku < b.sku ? -1 : (a.sku > b.sku ? 1 : 0);
  });
  return ranked.slice(0, top);
}

module.exports = { compareSku, filterItems, leaderboard };
