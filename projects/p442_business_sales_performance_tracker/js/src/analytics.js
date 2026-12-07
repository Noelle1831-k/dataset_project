"use strict";

const parser = require("./parser");
const query = require("./query");

function medianCents(amounts) {
  const ordered = amounts.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function topRegion(regionTotals) {
  const names = Array.from(regionTotals.keys());
  if (names.length === 0) {
    return "-";
  }
  names.sort((a, b) => {
    const left = regionTotals.get(a);
    const right = regionTotals.get(b);
    if (left !== right) {
      return right - left;
    }
    return query.compareText(a, b);
  });
  return names[0];
}

function outlierCount(amounts, mean) {
  if (mean <= 0) {
    return 0;
  }
  const limit = mean * 2;
  let hits = 0;
  for (const amount of amounts) {
    if (amount > limit) {
      hits += 1;
    }
  }
  return hits;
}

function runStats(ledger, tokens) {
  if (parser.arity(tokens) !== 1) {
    return "ERR SYNTAX";
  }
  const monthCheck = parser.checkMonth(tokens[1], true);
  if (monthCheck[0] !== "OK") {
    return monthCheck[0];
  }
  const rows = query.selectRows(ledger, "ALL", monthCheck[1], "ALL");
  const count = rows.length;
  let total = 0;
  let units = 0;
  const amounts = [];
  const regionTotals = new Map();
  for (const rec of rows) {
    total += rec.amount;
    units += rec.units;
    amounts.push(rec.amount);
    const region = rec.region;
    const current = regionTotals.get(region);
    regionTotals.set(region, (current === undefined ? 0 : current) + rec.amount);
  }
  if (count === 0) {
    return "STATS count=0 total=0 units=0 mean=0 median=0 max=0 min=0 regions=0 top=- outliers=0";
  }
  const ordered = amounts.slice().sort((a, b) => a - b);
  const mean = Math.floor(total / count);
  const med = medianCents(amounts);
  const high = ordered[ordered.length - 1];
  const low = ordered[0];
  const outliers = outlierCount(amounts, mean);
  const leader = topRegion(regionTotals);
  return [
    "STATS",
    "count=" + count,
    "total=" + total,
    "units=" + units,
    "mean=" + mean,
    "median=" + med,
    "max=" + high,
    "min=" + low,
    "regions=" + regionTotals.size,
    "top=" + leader,
    "outliers=" + outliers,
  ].join(" ");
}

module.exports = { medianCents, topRegion, outlierCount, runStats };
