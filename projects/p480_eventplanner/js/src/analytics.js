"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function median_price(prices) {
  if (prices.length === 0) {
    return 0;
  }
  const ordered = prices.slice().sort(function (a, b) {
    return a - b;
  });
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function cmd_stats(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const eid = parser.parse_int(toks[1], 1, 9999);
  if (eid === null) {
    return ["ERR ARG"];
  }
  const event = store.event(eid);
  if (event === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const plan = ranking.plan_event(store, event);
  const prices = [];
  let top_rating = 0;
  for (let i = 0; i < plan.assigned.length; i += 1) {
    const vendor = plan.assigned[i].vendor;
    prices.push(vendor.price);
    if (vendor.rating > top_rating) {
      top_rating = vendor.rating;
    }
  }
  const count = prices.length;
  const spent = event.budget - plan.remaining;
  const util = Math.floor(spent * 10000 / event.budget);
  const mean = count > 0 ? Math.floor(spent / count) : 0;
  const parts = ["STATS", eid, event.guests, event.budget, event.reqs.length,
    count, spent, plan.remaining, util, mean, median_price(prices), top_rating];
  return [parts.join(" ")];
}

module.exports = { median_price, cmd_stats };
