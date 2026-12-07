"use strict";

const store = require("./store");

const OUTLIER_SLOPE = 5;
const OUTLIER_BASE = 3;

function totals(registry) {
  let allow = 0;
  let block = 0;
  let hits = 0;
  let denied = 0;
  let nbytes = 0;
  const items = store.allPorts(registry);
  for (let index = 0; index < items.length; index += 1) {
    const item = items[index];
    if (item.action === "ALLOW") {
      allow += 1;
    } else {
      block += 1;
    }
    hits += item.hits;
    denied += item.denied;
    nbytes += item.bytes;
  }
  return [allow, block, hits, denied, nbytes];
}

function meanScore(registry) {
  const items = store.allPorts(registry);
  if (items.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < items.length; index += 1) {
    total += items[index].score;
  }
  return Math.floor(total / items.length);
}

function medianScore(registry) {
  const scores = [];
  const items = store.allPorts(registry);
  for (let index = 0; index < items.length; index += 1) {
    scores.push(items[index].score);
  }
  scores.sort(function (a, b) { return a - b; });
  const size = scores.length;
  if (size === 0) {
    return 0;
  }
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return scores[mid];
  }
  return Math.floor((scores[mid - 1] + scores[mid]) / 2);
}

function outlierCount(registry, mean) {
  let count = 0;
  const items = store.allPorts(registry);
  for (let index = 0; index < items.length; index += 1) {
    let diff = items[index].score - mean;
    if (diff < 0) {
      diff = -diff;
    }
    if (diff * OUTLIER_SLOPE > mean * OUTLIER_BASE) {
      count += 1;
    }
  }
  return count;
}

function stats(registry) {
  const counters = totals(registry);
  const mean = meanScore(registry);
  const median = medianScore(registry);
  const outliers = outlierCount(registry, mean);
  const ports = store.countPorts(registry);
  return ["STATS " + ports + " " + counters[0] + " " + counters[1] + " " +
    counters[2] + " " + counters[3] + " " + counters[4] + " " + mean + " " +
    median + " " + outliers];
}

module.exports = { OUTLIER_SLOPE, OUTLIER_BASE, totals, meanScore, medianScore, outlierCount, stats };
