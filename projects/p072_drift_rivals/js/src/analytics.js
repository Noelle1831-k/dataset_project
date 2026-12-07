"use strict";

// Aggregate statistics with integer mean/median and report formatting.

const { tdiv } = require("./parser");

function bestValues(world) {
  const values = [];
  for (const cid of world.orderedIds()) {
    values.push(world.cars[String(cid)].best);
  }
  return values;
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  const pair = ordered[mid - 1] + ordered[mid];
  return tdiv(pair, 2);
}

function buildStats(world) {
  const values = bestValues(world);
  const cars = values.length;
  let total = 0;
  let peak = 0;
  for (const value of values) {
    total += value;
    if (value > peak) {
      peak = value;
    }
  }
  let mean = 0;
  if (cars > 0) {
    mean = tdiv(total, cars);
  }
  return { cars, runs: world.runs, total, mean, median: medianOf(values),
           peak, damaged: world.damagedCount() };
}

function statsLine(report) {
  return "STATS cars=" + report.cars + " runs=" + report.runs
    + " total=" + report.total + " mean=" + report.mean
    + " median=" + report.median + " max=" + report.peak
    + " damaged=" + report.damaged;
}

module.exports = { bestValues, medianOf, buildStats, statsLine };
