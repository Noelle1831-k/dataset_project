"use strict";

const { selectProducts } = require("./query");

function compareRank(left, right) {
  const marginDifference = right.margin() - left.margin();
  if (marginDifference !== 0) {
    return marginDifference;
  }
  const profitDifference = right.profit() - left.profit();
  if (profitDifference !== 0) {
    return profitDifference;
  }
  if (left.pid < right.pid) {
    return -1;
  }
  if (left.pid > right.pid) {
    return 1;
  }
  return 0;
}

function orderProducts(store, category = null) {
  const items = selectProducts(store, category);
  items.sort(compareRank);
  return items;
}

function rankProducts(store, category, limit) {
  const ordered = orderProducts(store, category);
  return ordered.slice(0, Math.min(limit, ordered.length));
}

function rankLines(store, category, limit) {
  const selected = rankProducts(store, category, limit);
  const lines = ["OK RANK " + selected.length];
  let position = 0;
  for (const item of selected) {
    position += 1;
    lines.push("RANK " + [position, item.pid, item.margin(), item.profit()].join(" "));
  }
  return lines;
}

module.exports = { orderProducts, rankProducts, rankLines };
