"use strict";

/** Statistical rollups and the canonical REPORT renderer. */

const { ranked } = require("./search");

function medianOf(values) {
  const count = values.length;
  if (count === 0) return 0;
  const middle = Math.floor((count - 1) / 2);
  if (count % 2 === 1) return values[middle];
  return Math.floor((values[middle] + values[middle + 1]) / 2);
}

function percentileNearestRank(values, percent) {
  if (values.length === 0) return 0;
  const index = Math.floor(((values.length - 1) * percent) / 100);
  return values[index];
}

function evaluateMetrics(registry) {
  const pets = registry.list();
  const count = pets.length;
  const sum = registry.totalSum();
  if (count === 0) {
    return "REPORT count=0 sum=0 mean=0 median=0 p90=0 outliers=0 leader=-";
  }
  const mean = Math.floor(sum / count);
  const values = pets.map((pet) => pet.total).sort((left, right) => left - right);
  let outliers = 0;
  for (const value of values) {
    if (value > mean * 2) outliers += 1;
  }
  const leader = ranked(pets)[0].id;
  const median = medianOf(values);
  const p90 = percentileNearestRank(values, 90);
  return `REPORT count=${count} sum=${sum} mean=${mean} median=${median} p90=${p90} outliers=${outliers} leader=${leader}`;
}

module.exports = { medianOf, percentileNearestRank, evaluateMetrics };
