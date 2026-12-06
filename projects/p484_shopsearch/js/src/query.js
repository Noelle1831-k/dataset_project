"use strict";
// Read-side predicates: category scans, keyword search and offer listings.

const store = require("./store");

function inCategory(product, category) {
  return category === "*" || product.category === category;
}

function isVisible(product) {
  return product.stock > 0;
}

function eligible(state, category) {
  const pool = [];
  const ids = Object.keys(state.products);
  for (let i = 0; i < ids.length; i += 1) {
    const product = state.products[ids[i]];
    if (inCategory(product, category) && isVisible(product)) {
      pool.push(product);
    }
  }
  return pool;
}

function search(state, keyword) {
  const needle = keyword.toLowerCase();
  const pool = [];
  const ids = Object.keys(state.products);
  for (let i = 0; i < ids.length; i += 1) {
    const product = state.products[ids[i]];
    if (!isVisible(product)) {
      continue;
    }
    if (product.name.toLowerCase().indexOf(needle) >= 0) {
      pool.push(product);
    }
  }
  return pool;
}

function filterRange(state, category, minPrice, maxPrice, minRating) {
  const pool = [];
  const candidates = eligible(state, category);
  for (let i = 0; i < candidates.length; i += 1) {
    const product = candidates[i];
    const best = store.bestPrice(product);
    const rating = store.effectiveRating(product);
    if (best < minPrice || best > maxPrice) {
      continue;
    }
    if (rating < minRating) {
      continue;
    }
    pool.push(product);
  }
  return pool;
}

function compareOffers(left, right) {
  if (left[1] !== right[1]) {
    return left[1] - right[1];
  }
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  return 0;
}

function offerRows(product) {
  const rows = [["RET", product.price]];
  const keys = Object.keys(product.offers);
  for (let i = 0; i < keys.length; i += 1) {
    rows.push([keys[i], product.offers[keys[i]]]);
  }
  rows.sort(compareOffers);
  return rows;
}

function totalOffers(state, category) {
  let total = 0;
  const pool = eligible(state, category);
  for (let i = 0; i < pool.length; i += 1) {
    total += store.offerCount(pool[i]);
  }
  return total;
}

module.exports = { inCategory, isVisible, eligible, search, filterRange, offerRows, totalOffers };
