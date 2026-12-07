"use strict";

function scanCatalog(products, soldBySku, minPrice, maxPrice, sortKey, order, limit) {
  const rows = products.filter((product) => product.price >= minPrice && product.price <= maxPrice).map((product) => ({
    sku: product.sku,
    price: product.price,
    stock: product.qty,
    sold: soldBySku[product.sku] ?? 0,
  }));
  const count = rows.length;
  rows.sort((left, right) => compareRows(left, right, sortKey, order));
  return { count, rows: rows.slice(0, limit) };
}

function sortKeyForRow(row, sortKey, order) {
  const primary = order === "desc" ? -row[sortKey] : row[sortKey];
  if (primary !== 0) return primary;
  return 0;
}

function compareRows(left, right, sortKey, order) {
  if (sortKey === "sku") {
    if (left.sku === right.sku) return 0;
    const before = left.sku < right.sku ? -1 : 1;
    return order === "desc" ? -before : before;
  }
  const a = sortKeyForRow(left, sortKey, order);
  const b = sortKeyForRow(right, sortKey, order);
  if (a < b) return -1;
  if (a > b) return 1;
  if (left.sku < right.sku) return -1;
  if (left.sku > right.sku) return 1;
  return 0;
}

module.exports = { scanCatalog, sortKeyForRow, compareRows };
