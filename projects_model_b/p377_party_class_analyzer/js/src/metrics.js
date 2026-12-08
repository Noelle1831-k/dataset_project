"use strict";

const { totalOf } = require("./domain");

function isqrt(value) {
  // Integer Newton iteration avoids any floating-point square root.
  if (value <= 0) {
    return 0;
  }
  let root = value;
  let guess = Math.floor((root + 1) / 2);
  while (guess < root) {
    root = guess;
    guess = Math.floor((root + Math.floor(value / root)) / 2);
  }
  return root;
}

function medianLow(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function spread(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = Math.floor(total / count);
  let squares = 0;
  for (const value of values) {
    const delta = value - mean;
    squares += delta * delta;
  }
  return isqrt(Math.floor(squares / count));
}

function balanceBp(lowest, highest) {
  if (highest <= 0) {
    return 0;
  }
  return Math.floor((lowest * 1000) / highest);
}

function pickTop(members) {
  let best = null;
  for (const member of members) {
    if (best === null || totalOf(member) > totalOf(best)) {
      best = member;
    }
  }
  return best === null ? "-" : best.ident;
}

function reportLine(registry) {
  const members = registry.members();
  const count = members.length;
  const sums = registry.columnSums();
  if (count === 0) {
    return "REPORT count=0 atk_mean=0 def_mean=0 sup_mean=0 atk_median=0 sd_total=0 balance=0 top=-";
  }
  const atkMean = Math.floor(sums.atk / count);
  const defMean = Math.floor(sums.def / count);
  const supMean = Math.floor(sums.sup / count);
  const atkMedian = medianLow(members.map((member) => member.atk));
  const sdTotal = spread(members.map((member) => totalOf(member)));
  const lowest = Math.min(sums.atk, sums.def, sums.sup);
  const highest = Math.max(sums.atk, sums.def, sums.sup);
  const balance = balanceBp(lowest, highest);
  const top = pickTop(members);
  return [
    "REPORT",
    "count=" + count,
    "atk_mean=" + atkMean,
    "def_mean=" + defMean,
    "sup_mean=" + supMean,
    "atk_median=" + atkMedian,
    "sd_total=" + sdTotal,
    "balance=" + balance,
    "top=" + top,
  ].join(" ");
}

module.exports = { isqrt, medianLow, spread, balanceBp, pickTop, reportLine };
