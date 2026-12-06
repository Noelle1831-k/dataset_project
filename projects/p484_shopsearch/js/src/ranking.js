"use strict";
// Deterministic multi-key ordering: keyword ranking, price scans and TOP scores.

const query = require("./query");
const store = require("./store");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compositeScore(product) {
  const effective = store.effectiveRating(product);
  const reviewAvg = store.reviewAvgBp(product);
  const best = store.bestPrice(product);
  let bonus = 1000 - Math.floor(best / 50);
  if (bonus < 0) {
    bonus = 0;
  }
  let buzz = product.reviews * 20;
  if (buzz > 2000) {
    buzz = 2000;
  }
  return effective * 4 + reviewAvg * 3 + buzz + bonus;
}

function searchOrder(pool) {
  pool.sort(function (left, right) {
    const ratingDelta = store.effectiveRating(right) - store.effectiveRating(left);
    if (ratingDelta !== 0) {
      return ratingDelta;
    }
    const priceDelta = store.bestPrice(left) - store.bestPrice(right);
    if (priceDelta !== 0) {
      return priceDelta;
    }
    return compareIds(left.id, right.id);
  });
  return pool;
}

function filterOrder(pool) {
  pool.sort(function (left, right) {
    const priceDelta = store.bestPrice(left) - store.bestPrice(right);
    if (priceDelta !== 0) {
      return priceDelta;
    }
    const ratingDelta = store.effectiveRating(right) - store.effectiveRating(left);
    if (ratingDelta !== 0) {
      return ratingDelta;
    }
    return compareIds(left.id, right.id);
  });
  return pool;
}

function topProducts(state, k, category) {
  const pool = query.eligible(state, category);
  pool.sort(function (left, right) {
    const scoreDelta = compositeScore(right) - compositeScore(left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    if (left.reviews !== right.reviews) {
      return right.reviews - left.reviews;
    }
    const priceDelta = store.bestPrice(left) - store.bestPrice(right);
    if (priceDelta !== 0) {
      return priceDelta;
    }
    return compareIds(left.id, right.id);
  });
  if (pool.length > k) {
    return pool.slice(0, k);
  }
  return pool;
}

module.exports = { compareIds, compositeScore, searchOrder, filterOrder, topProducts };
