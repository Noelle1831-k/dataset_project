"use strict";

const { collectMetric } = require("./store");

function inBounds(value, lo, hi) {
  if (value < lo) {
    return false;
  }
  if (value > hi) {
    return false;
  }
  return true;
}

function boundsOk(lo, hi) {
  return lo <= hi;
}

function select(store, metric, lo, hi) {
  const picked = [];
  const candidates = collectMetric(store, metric);
  for (let i = 0; i < candidates.length; i += 1) {
    const item = candidates[i];
    if (!inBounds(item.value, lo, hi)) {
      continue;
    }
    picked.push(item);
  }
  return picked;
}

function rangeScan(store, metric, lo, hi) {
  const pairs = [];
  const picked = select(store, metric, lo, hi);
  for (let i = 0; i < picked.length; i += 1) {
    pairs.push({ value: picked[i].value, id: picked[i].id });
  }
  pairs.sort((left, right) => {
    if (left.value !== right.value) {
      return left.value - right.value;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return pairs;
}

module.exports = { inBounds, boundsOk, select, rangeScan };
