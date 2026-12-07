"use strict";

function comparePid(left, right) {
  if (left.pid < right.pid) {
    return -1;
  }
  if (left.pid > right.pid) {
    return 1;
  }
  return 0;
}

function selectProducts(store, category = null) {
  let items = store.values();
  if (category !== null) {
    items = items.filter((item) => item.category === category);
  }
  items.sort(comparePid);
  return items;
}

function formatItem(product) {
  return "ITEM " + [
    product.pid,
    product.name,
    product.revenue,
    product.cost,
    product.profit(),
    product.margin(),
    product.category,
  ].join(" ");
}

function listProducts(store, category = null) {
  const items = selectProducts(store, category);
  const lines = ["OK LIST " + items.length];
  for (const product of items) {
    lines.push(formatItem(product));
  }
  return lines;
}

module.exports = { selectProducts, formatItem, listProducts };
