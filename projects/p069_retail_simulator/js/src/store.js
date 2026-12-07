"use strict";

const MAX_PRODUCTS = 50;

function emptyStore() {
  return {
    ready: false,
    cash: 0,
    capacity: 0,
    fee: 0,
    fees: 0,
    products: [],
    history: [],
  };
}

function createStore(cash, capacity, fee) {
  const state = emptyStore();
  state.ready = true;
  state.cash = cash;
  state.capacity = capacity;
  state.fee = fee;
  return state;
}

function effectivePrice(product) {
  const value = Math.floor(product.price * (10000 - product.promo) / 10000);
  return value > 1 ? value : 1;
}

function productProfit(product) {
  return product.revenue - product.cost * product.sold;
}

function findProduct(store, productId) {
  let index = 0;
  while (index < store.products.length) {
    if (store.products[index].id === productId) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function copyProduct(product) {
  return {
    id: product.id,
    name: product.name,
    category: product.category,
    cost: product.cost,
    price: product.price,
    stock: product.stock,
    promo: product.promo,
    sold: product.sold,
    revenue: product.revenue,
  };
}

function makeSnapshot(store) {
  const rows = [];
  for (const product of store.products) {
    rows.push(copyProduct(product));
  }
  return {
    cash: store.cash,
    fees: store.fees,
    capacity: store.capacity,
    fee: store.fee,
    products: rows,
  };
}

function restoreSnapshot(store, snap) {
  store.cash = snap.cash;
  store.fees = snap.fees;
  store.capacity = snap.capacity;
  store.fee = snap.fee;
  store.products = [];
  for (const product of snap.products) {
    store.products.push(copyProduct(product));
  }
}

module.exports = {
  MAX_PRODUCTS,
  emptyStore,
  createStore,
  effectivePrice,
  productProfit,
  findProduct,
  copyProduct,
  makeSnapshot,
  restoreSnapshot,
};
