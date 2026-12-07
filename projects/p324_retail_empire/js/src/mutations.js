"use strict";

const { Product, Store, categoryFactor } = require("./store");

class OpError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function sortedSkus(store) {
  const keys = Array.from(store.products.keys());
  keys.sort(function (a, b) {
    return a - b;
  });
  return keys;
}

function opInit(cash, capacity) {
  const store = new Store(cash, capacity);
  return { store, lines: ["OK INIT " + cash + " " + capacity] };
}

function opAdd(store, sku, name, price, cost, stock, category) {
  if (store.find(sku) !== undefined) {
    throw new OpError("ERR DUP_SKU");
  }
  if (stock > store.freeCapacity()) {
    throw new OpError("ERR CAPACITY");
  }
  const purchase = cost * stock;
  if (purchase > store.cash) {
    throw new OpError("ERR NO_CASH");
  }
  store.cash -= purchase;
  const product = new Product(sku, name, price, cost, stock, category);
  store.add(product);
  return ["OK ADD " + sku + " " + store.freeCapacity()];
}

function opPrice(store, sku, price) {
  const product = store.find(sku);
  if (product === undefined) {
    throw new OpError("ERR NO_SKU");
  }
  product.price = price;
  return ["OK PRICE " + sku + " " + price];
}

function opBuy(store, sku, qty) {
  const product = store.find(sku);
  if (product === undefined) {
    throw new OpError("ERR NO_SKU");
  }
  if (qty > store.freeCapacity()) {
    throw new OpError("ERR CAPACITY");
  }
  const purchase = product.cost * qty;
  if (purchase > store.cash) {
    throw new OpError("ERR NO_CASH");
  }
  store.cash -= purchase;
  product.stock += qty;
  return ["OK BUY " + sku + " " + qty + " " + store.cash];
}

function opMarket(store, budget) {
  if (budget > store.cash) {
    throw new OpError("ERR NO_CASH");
  }
  store.cash -= budget;
  store.marketingSpent += budget;
  store.awareness += Math.floor(budget / 100);
  if (store.awareness > 200) {
    store.awareness = 200;
  }
  return ["OK MARKET " + budget + " " + store.awareness];
}

function demandFor(product, awareness) {
  let fair = product.cost * 2;
  if (fair < 1) {
    fair = 1;
  }
  let base;
  if (product.price <= fair) {
    base = 8 + Math.floor(((fair - product.price) * 20) / fair);
  } else {
    base = 8 - Math.floor(((product.price - fair) * 8) / fair);
    if (base < 0) {
      base = 0;
    }
  }
  const scored = Math.floor((base * categoryFactor(product.category)) / 10);
  return Math.floor((scored * (100 + awareness)) / 100);
}

function opStep(store) {
  let unitsTotal = 0;
  let revenueTotal = 0;
  for (const sku of sortedSkus(store)) {
    const product = store.products.get(sku);
    if (product.stock <= 0) {
      continue;
    }
    const demand = demandFor(product, store.awareness);
    const units = demand < product.stock ? demand : product.stock;
    if (units <= 0) {
      continue;
    }
    product.stock -= units;
    product.sold += units;
    const revenue = units * product.price;
    product.revenue += revenue;
    unitsTotal += units;
    revenueTotal += revenue;
  }
  store.turn += 1;
  store.cash += revenueTotal;
  const overhead = 100 + Math.floor(store.capacity / 10) + store.turn * 5;
  store.cash -= overhead;
  store.overheadPaid += overhead;
  store.awareness = Math.floor(store.awareness * 4 / 5);
  return ["OK STEP " + store.turn + " " + unitsTotal + " " +
    revenueTotal + " " + store.cash];
}

module.exports = {
  OpError, opInit, opAdd, opPrice, opBuy, opMarket, demandFor, opStep
};
