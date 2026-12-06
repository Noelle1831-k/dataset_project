"use strict";
// Catalog container and pure accessors; null-prototype maps keep token ids safe.

function createStore() {
  return { products: Object.create(null), history: [] };
}

function makeProduct(pid, name, category, price, rating, stock) {
  return {
    id: pid,
    name: name,
    category: category,
    price: price,
    rating: rating,
    stock: stock,
    reviews: 0,
    reviewSum: 0,
    offers: Object.create(null),
  };
}

function hasProduct(state, pid) {
  return Object.prototype.hasOwnProperty.call(state.products, pid);
}

function getProduct(state, pid) {
  if (!hasProduct(state, pid)) {
    return null;
  }
  return state.products[pid];
}

function putProduct(state, pid, product) {
  state.products[pid] = product;
}

function dropProduct(state, pid) {
  if (!hasProduct(state, pid)) {
    return false;
  }
  delete state.products[pid];
  return true;
}

function cloneProduct(product) {
  const copy = Object.assign({}, product);
  copy.offers = Object.assign(Object.create(null), product.offers);
  return copy;
}

function bestPrice(product) {
  let best = product.price;
  const keys = Object.keys(product.offers);
  for (let i = 0; i < keys.length; i += 1) {
    const price = product.offers[keys[i]];
    if (price < best) {
      best = price;
    }
  }
  return best;
}

function worstPrice(product) {
  let worst = product.price;
  const keys = Object.keys(product.offers);
  for (let i = 0; i < keys.length; i += 1) {
    const price = product.offers[keys[i]];
    if (price > worst) {
      worst = price;
    }
  }
  return worst;
}

function offerCount(product) {
  return Object.keys(product.offers).length;
}

function reviewAvgBp(product) {
  if (product.reviews <= 0) {
    return 0;
  }
  return Math.floor((product.reviewSum * 10000) / (product.reviews * 5));
}

function effectiveRating(product) {
  if (product.reviews <= 0) {
    return product.rating;
  }
  return Math.floor((product.rating + reviewAvgBp(product)) / 2);
}

module.exports = {
  createStore,
  makeProduct,
  hasProduct,
  getProduct,
  putProduct,
  dropProduct,
  cloneProduct,
  bestPrice,
  worstPrice,
  offerCount,
  reviewAvgBp,
  effectiveRating,
};
