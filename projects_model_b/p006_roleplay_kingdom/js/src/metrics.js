"use strict";

const { powerOf } = require("./domain");

function mean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((percent * ordered.length + 99) / 100) - 1;
  return ordered[Math.max(0, Math.min(index, ordered.length - 1))];
}

function createMetrics(registry) {
  function rollup() {
    const powers = registry.all().map(powerOf);
    const stability = registry.all().map((k) => k.stability);
    if (powers.length === 0) {
      return "METRICS count=0 power_min=0 power_mean=0 power_median=0 power_p90=0 stability_mean=0";
    }
    return `METRICS count=${powers.length} power_min=${Math.min(...powers)} ` +
      `power_mean=${mean(powers)} power_median=${median(powers)} ` +
      `power_p90=${percentile(powers, 90)} stability_mean=${mean(stability)}`;
  }
  return { rollup, mean, median, percentile };
}

function formatState(registry, turns) {
  let gold = 0;
  let food = 0;
  let troops = 0;
  let pop = 0;
  for (const k of registry.all()) {
    gold += k.gold;
    food += k.food;
    troops += k.troops;
    pop += k.pop;
  }
  const pairs = registry.pairCounts();
  return `STATE kingdoms=${registry.all().length} turns=${turns} gold=${gold} ` +
    `food=${food} troops=${troops} pop=${pop} allies=${pairs.allies} wars=${pairs.wars}`;
}

module.exports = { createMetrics, formatState, mean, median, percentile };
