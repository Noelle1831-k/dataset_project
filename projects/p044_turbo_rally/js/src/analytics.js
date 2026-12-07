"use strict";

const { parseCount } = require("./parser");
const { FINISHED, RETIRED, ERR_ARGS } = require("./mutations");
const { finishedRows } = require("./ranking");

function countStatus(store, code) {
  let total = 0;
  for (const vehicle of store.vehicles) {
    if (vehicle.status === code) {
      total += 1;
    }
  }
  return total;
}

function totalDamage(store) {
  let total = 0;
  for (const vehicle of store.vehicles) {
    total += vehicle.damage;
  }
  return total;
}

function floorMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((values.length - 1) / 2);
  return values[index];
}

function timeStats(store) {
  const rows = finishedRows(store);
  const times = rows.map((vehicle) => vehicle.total_ms);
  times.sort((a, b) => a - b);
  const mean = floorMean(times);
  const median = lowerMedian(times);
  const best = times[0];
  const worst = times[times.length - 1];
  return [mean, median, best, worst, rows[0].vid];
}

function formatStats(store) {
  const lines = [`STATS ${store.vehicles.length} ${countStatus(store, FINISHED)} ${countStatus(store, RETIRED)} ${totalDamage(store)}`];
  if (countStatus(store, FINISHED) > 0) {
    const [mean, median, best, worst, bestVid] = timeStats(store);
    lines.push(`TIMES ${mean} ${median} ${best} ${worst}`);
    lines.push(`BEST ${bestVid}`);
  }
  return lines;
}

function doStats(store, tokens) {
  if (!parseCount(tokens, 1, 1)) {
    return [[ERR_ARGS], false];
  }
  return [formatStats(store), false];
}

function summary(store) {
  return `GARAGE ${store.vehicles.length} ${totalDamage(store)}`;
}

module.exports = {
  countStatus, totalDamage, floorMean, lowerMedian,
  timeStats, formatStats, doStats, summary,
};
