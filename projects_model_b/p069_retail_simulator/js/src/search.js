"use strict";

const { DomainFailure } = require("./domain");
const { LexFailure, decodeNonNegative } = require("./lexer");

const FILTER_FIELDS = [
  "min_price",
  "max_price",
  "min_stock",
  "max_stock",
  "sort",
  "limit",
];
const SORT_MODES = ["sku", "price", "stock", "sold", "margin"];

function numberField(fields, name, fallback) {
  if (!Object.prototype.hasOwnProperty.call(fields, name)) {
    return fallback;
  }
  return decodeNonNegative(fields[name]);
}

function parseFilter(fields) {
  for (const key of Object.keys(fields)) {
    if (!FILTER_FIELDS.includes(key)) {
      throw new LexFailure("ERR SYNTAX");
    }
  }
  const lowPrice = numberField(fields, "min_price", 0);
  const highPrice = numberField(fields, "max_price", 1e15);
  const lowStock = numberField(fields, "min_stock", 0);
  const highStock = numberField(fields, "max_stock", 1e15);
  if (lowPrice > highPrice || lowStock > highStock) {
    throw new DomainFailure("ERR RANGE");
  }
  const mode = (fields.sort === undefined ? "sku" : fields.sort).toLowerCase();
  if (!SORT_MODES.includes(mode)) {
    throw new DomainFailure("ERR ARG");
  }
  const limit = numberField(fields, "limit", 10);
  if (limit < 1 || limit > 100) {
    throw new DomainFailure("ERR ARG");
  }
  return {
    minPrice: lowPrice,
    maxPrice: highPrice,
    minStock: lowStock,
    maxStock: highStock,
    sort: mode,
    limit,
  };
}

function compareSku(left, right) {
  if (left.sku < right.sku) {
    return -1;
  }
  if (left.sku > right.sku) {
    return 1;
  }
  return 0;
}

function filterProducts(state, criteria) {
  if (!state.initialized) {
    throw new DomainFailure("ERR STATE");
  }
  const rows = Object.values(state.products).filter((item) => {
    if (item.price < criteria.minPrice || item.price > criteria.maxPrice) {
      return false;
    }
    return item.stock >= criteria.minStock && item.stock <= criteria.maxStock;
  });
  if (criteria.sort === "price") {
    rows.sort((left, right) => left.price - right.price || compareSku(left, right));
  } else if (criteria.sort === "stock") {
    rows.sort((left, right) => right.stock - left.stock || compareSku(left, right));
  } else if (criteria.sort === "sold") {
    rows.sort((left, right) => right.sold - left.sold || compareSku(left, right));
  } else if (criteria.sort === "margin") {
    rows.sort((left, right) => right.margin - left.margin || compareSku(left, right));
  } else {
    rows.sort(compareSku);
  }
  return { matched: rows.length, rows: rows.slice(0, criteria.limit) };
}

function topProducts(state, count) {
  const ranked = Object.values(state.products).sort((left, right) => {
    return (
      right.margin - left.margin ||
      right.revenue - left.revenue ||
      compareSku(left, right)
    );
  });
  return ranked.slice(0, count);
}

module.exports = { parseFilter, filterProducts, topProducts, compareSku };
