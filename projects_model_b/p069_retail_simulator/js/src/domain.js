"use strict";

const CAPITAL_MAX = 1e15;
const PRICE_MAX = 1000000;
const STOCK_MAX = 100000;
const REPUTATION_MAX = 10000;
const PRODUCT_MAX = 200;
const STATUS_OK = "OK";

class DomainFailure extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createEmptyState() {
  return {
    capital: 0,
    reputation: 0,
    tick: 0,
    initialized: false,
    products: {},
  };
}

function cloneProduct(item) {
  return {
    sku: item.sku,
    price: item.price,
    cost: item.cost,
    stock: item.stock,
    sold: item.sold,
    revenue: item.revenue,
    margin: item.margin,
  };
}

function cloneState(state) {
  const products = {};
  for (const sku of Object.keys(state.products)) {
    products[sku] = cloneProduct(state.products[sku]);
  }
  return {
    capital: state.capital,
    reputation: state.reputation,
    tick: state.tick,
    initialized: state.initialized,
    products,
  };
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function inventoryValue(products) {
  let total = 0;
  for (const item of Object.values(products)) {
    total += item.stock * item.cost;
  }
  return total;
}

function equityValue(state) {
  return state.capital + inventoryValue(state.products);
}

function buildProduct(sku, price, cost, stock) {
  return {
    sku,
    price,
    cost,
    stock,
    sold: 0,
    revenue: 0,
    margin: 0,
  };
}

function validateBounds(price, cost, stock) {
  if (price < 1 || price > PRICE_MAX || cost < 0 || cost > PRICE_MAX) {
    throw new DomainFailure("ERR ARG");
  }
  if (stock < 0 || stock > STOCK_MAX) {
    throw new DomainFailure("ERR ARG");
  }
}

module.exports = {
  CAPITAL_MAX,
  PRICE_MAX,
  STOCK_MAX,
  REPUTATION_MAX,
  PRODUCT_MAX,
  STATUS_OK,
  DomainFailure,
  createEmptyState,
  cloneProduct,
  cloneState,
  clamp,
  inventoryValue,
  equityValue,
  buildProduct,
  validateBounds,
};
