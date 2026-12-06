"use strict";
// Aggregate statistics with integer means and a lower-median price.

const query = require("./query");
const store = require("./store");

function summarize(state, category) {
  const pool = query.eligible(state, category);
  const count = pool.length;
  if (count === 0) {
    return { count: 0, min: 0, max: 0, avg: 0, median: 0, avgRating: 0, offers: 0 };
  }
  const prices = [];
  let ratingTotal = 0;
  for (let i = 0; i < pool.length; i += 1) {
    prices.push(store.bestPrice(pool[i]));
    ratingTotal += store.effectiveRating(pool[i]);
  }
  prices.sort(function (left, right) {
    return left - right;
  });
  let total = 0;
  for (let i = 0; i < prices.length; i += 1) {
    total += prices[i];
  }
  return {
    count: count,
    min: prices[0],
    max: prices[count - 1],
    avg: Math.floor(total / count),
    median: prices[Math.floor((count - 1) / 2)],
    avgRating: Math.floor(ratingTotal / count),
    offers: query.totalOffers(state, category),
  };
}

function statsLine(state, category) {
  const summary = summarize(state, category);
  return "STATS " + summary.count + " " + summary.min + " " + summary.max + " " +
    summary.avg + " " + summary.median + " " + summary.avgRating + " " + summary.offers;
}

module.exports = { summarize, statsLine };
