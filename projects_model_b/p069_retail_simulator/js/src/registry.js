"use strict";

const {
  PRODUCT_MAX,
  DomainFailure,
  buildProduct,
  inventoryValue: sumInventory,
} = require("./domain");

function createRegistry(initialState) {
  let state = initialState;

  function count() {
    return Object.keys(state.products).length;
  }

  function has(sku) {
    return Object.prototype.hasOwnProperty.call(state.products, sku);
  }

  function get(sku) {
    if (!has(sku)) {
      throw new DomainFailure("ERR NOT_FOUND");
    }
    return state.products[sku];
  }

  function add(sku, price, cost, stock) {
    if (has(sku)) {
      throw new DomainFailure("ERR EXISTS");
    }
    if (count() >= PRODUCT_MAX) {
      throw new DomainFailure("ERR LIMIT");
    }
    const item = buildProduct(sku, price, cost, stock);
    state.products[sku] = item;
    return item;
  }

  function attach(nextState) {
    state = nextState;
  }

  function sortedProducts() {
    return Object.keys(state.products)
      .sort()
      .map((sku) => state.products[sku]);
  }

  function inventoryValue() {
    return sumInventory(state.products);
  }

  return {
    count,
    has,
    get,
    add,
    attach,
    sortedProducts,
    inventoryValue,
  };
}

module.exports = { createRegistry };
