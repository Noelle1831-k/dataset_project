"use strict";

const { Product } = require("./domain");

function createRegistry() {
  const items = new Map();

  function clone() {
    const other = createRegistry();
    for (const product of items.values()) other.put(product.clone());
    return other;
  }

  function put(product) {
    items.set(product.sku, product);
    return product;
  }

  function get(sku) {
    return items.get(sku);
  }

  function totalStock() {
    let total = 0;
    for (const product of items.values()) total += product.qty;
    return total;
  }

  function products() {
    return Array.from(items.values()).sort((left, right) => {
      if (left.sku < right.sku) return -1;
      if (left.sku > right.sku) return 1;
      return 0;
    });
  }

  function restock(sku, qty, cost, price) {
    let product = items.get(sku);
    if (product === undefined) {
      product = new Product(sku, qty, cost, price);
    } else {
      product.qty += qty;
      product.cost = cost;
      product.price = price;
    }
    items.set(sku, product);
    return product;
  }

  return { clone, put, get, totalStock, products, restock };
}

module.exports = { createRegistry };
