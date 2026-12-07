"use strict";

const { isWord } = require("./parser");
const { findProduct } = require("./store");
const { recordSnapshot } = require("./history");

function addProduct(store, productId, name, category, cost, price, stock) {
  if (!isWord(productId) || !isWord(name) || !isWord(category)) {
    return "ERR_WORD";
  }
  if (findProduct(store, productId) >= 0) {
    return "ERR_DUPLICATE";
  }
  if (store.products.length >= store.capacity) {
    return "ERR_CAPACITY";
  }
  const purchase = cost * stock;
  if (purchase > store.cash) {
    return "ERR_FUNDS";
  }
  recordSnapshot(store);
  store.cash -= purchase;
  store.products.push({
    id: productId,
    name,
    category,
    cost,
    price,
    stock,
    promo: 0,
    sold: 0,
    revenue: 0,
  });
  return "";
}

function updateProduct(store, productId, price, stock, promo) {
  const index = findProduct(store, productId);
  if (index < 0) {
    return "ERR_NOT_FOUND";
  }
  const product = store.products[index];
  const extra = stock - product.stock;
  let purchase = 0;
  if (extra > 0) {
    purchase = extra * product.cost;
    if (purchase > store.cash) {
      return "ERR_FUNDS";
    }
  }
  recordSnapshot(store);
  store.cash -= purchase;
  product.price = price;
  product.stock = stock;
  product.promo = promo;
  return "";
}

function deleteProduct(store, productId) {
  const index = findProduct(store, productId);
  if (index < 0) {
    return "ERR_NOT_FOUND";
  }
  recordSnapshot(store);
  store.products.splice(index, 1);
  return "";
}

function advanceDays(store, days) {
  recordSnapshot(store);
  let soldTotal = 0;
  let revenueTotal = 0;
  let feesTotal = 0;
  let day = 1;
  while (day <= days) {
    let index = 0;
    for (const product of store.products) {
      if (product.stock <= 0) {
        index += 1;
        continue;
      }
      let eff = Math.floor(product.price * (10000 - product.promo) / 10000);
      if (eff < 1) {
        eff = 1;
      }
      let demand = 2 + Math.floor(product.cost * 10 / eff);
      demand += Math.floor(product.promo / 1000);
      demand += (day + index) % 3;
      const sold = demand < product.stock ? demand : product.stock;
      const revenue = eff * sold;
      product.stock -= sold;
      product.sold += sold;
      product.revenue += revenue;
      store.cash += revenue;
      soldTotal += sold;
      revenueTotal += revenue;
      index += 1;
    }
    store.cash -= store.fee;
    store.fees += store.fee;
    feesTotal += store.fee;
    day += 1;
  }
  return { sold: soldTotal, revenue: revenueTotal, fees: feesTotal };
}

module.exports = { addProduct, updateProduct, deleteProduct, advanceDays };
