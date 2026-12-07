"use strict";

const query = require("./query");
const store = require("./store");

function median(sortedPrices) {
  const n = sortedPrices.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return sortedPrices[Math.floor(n / 2)];
  }
  const lo = sortedPrices[n / 2 - 1];
  const hi = sortedPrices[n / 2];
  return Math.floor((lo + hi) / 2);
}

function mean(prices) {
  if (prices.length === 0) {
    return 0;
  }
  let total = 0;
  for (const price of prices) {
    total += price;
  }
  return Math.floor(total / prices.length);
}

function buildStats(state, undoDepth) {
  const prices = query.priceList(state);
  const net = state.revenue - state.cost;
  const best = query.bestByNet(state);
  let topName = "-";
  let topNet = 0;
  if (best !== null) {
    topName = best[0];
    topNet = best[1];
  }
  const lines = [
    "CASH " + state.cash,
    "TICK " + state.tick,
    "STOCK " + state.stock,
    "DISHES " + query.menuSize(state),
    "STAFF " + state.staff.length,
    "ACTIVE " + query.countActiveStaff(state),
    "REVENUE " + state.revenue,
    "PROFIT " + net,
    "PLATES " + state.plates,
    "UNITCOST " + store.UNIT_COST,
    "UNDO " + undoDepth,
    "AVGPRICE " + mean(prices),
    "MEDIAN " + median(prices),
    "TOP " + topName + " " + topNet,
  ];
  return lines.join("\n");
}

module.exports = { median, mean, buildStats };
