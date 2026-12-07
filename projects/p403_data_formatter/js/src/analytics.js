"use strict";

function medianScore(scores) {
  const n = scores.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return scores[Math.floor(n / 2)];
  }
  return Math.floor((scores[n / 2 - 1] + scores[n / 2]) / 2);
}

function lexCompare(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function statsReport(store) {
  const records = store.allRecords();
  const n = records.length;
  if (n === 0) {
    return [
      "COUNT 0", "ACTIVE 0", "SCORE_SUM 0", "SCORE_MEAN 0",
      "SCORE_MEDIAN 0", "SCORE_MIN 0", "SCORE_MAX 0",
      "DISTINCT_CITY 0", "DUP_NAMES 0", "TOP_CITY -",
    ];
  }
  let total = 0;
  let active = 0;
  const scores = [];
  const cities = new Set();
  const cityCounts = new Map();
  const names = new Set();
  for (const record of records) {
    total += record.score;
    active += record.active;
    scores.push(record.score);
    cities.add(record.city);
    names.add(record.name);
    cityCounts.set(record.city, (cityCounts.get(record.city) || 0) + 1);
  }
  scores.sort((a, b) => a - b);
  const cityKeys = Array.from(cityCounts.keys()).sort((a, b) => {
    const byCount = cityCounts.get(b) - cityCounts.get(a);
    return byCount !== 0 ? byCount : lexCompare(a, b);
  });
  return [
    "COUNT " + n,
    "ACTIVE " + active,
    "SCORE_SUM " + total,
    "SCORE_MEAN " + Math.floor(total / n),
    "SCORE_MEDIAN " + medianScore(scores),
    "SCORE_MIN " + scores[0],
    "SCORE_MAX " + scores[n - 1],
    "DISTINCT_CITY " + cities.size,
    "DUP_NAMES " + (n - names.size),
    "TOP_CITY " + cityKeys[0],
  ];
}

module.exports = { medianScore, lexCompare, statsReport };
