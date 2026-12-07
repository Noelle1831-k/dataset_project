"use strict";

function meanOf(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianOf(sortedValues) {
  if (sortedValues.length === 0) {
    return 0;
  }
  return sortedValues[Math.floor((sortedValues.length - 1) / 2)];
}

function countOutliers(values, mean) {
  let hits = 0;
  if (mean <= 0) {
    return hits;
  }
  for (const value of values) {
    if (value > mean * 2) {
      hits += 1;
    }
  }
  return hits;
}

function cmdStats(sq) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  const values = [];
  let kills = 0;
  let damage = 0;
  for (const plane of sq.planes) {
    values.push(plane.power());
    kills += plane.kills;
    damage += plane.damage;
  }
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = meanOf(total, count);
  const ordered = values.slice().sort((a, b) => a - b);
  const median = medianOf(ordered);
  let maximum = 0;
  let minimum = 0;
  if (count > 0) {
    maximum = ordered[count - 1];
    minimum = ordered[0];
  }
  const outliers = countOutliers(values, mean);
  return "OK STATS " + count + " " + total + " " + mean + " " + median + " " + maximum + " " + minimum + " " + kills + " " + damage + " " + outliers;
}

module.exports = { cmdStats, meanOf, medianOf, countOutliers };
