"use strict";

function progressValues(race) {
  const vals = [];
  for (const rc of race.cars) {
    vals.push(rc.progress);
  }
  return vals;
}

function totalOf(vals) {
  let total = 0;
  for (const v of vals) {
    total += v;
  }
  return total;
}

function floorMean(vals) {
  if (vals.length === 0) {
    return 0;
  }
  const total = totalOf(vals);
  return Math.floor(total / vals.length);
}

function medianValue(vals) {
  if (vals.length === 0) {
    return 0;
  }
  const ordered = vals.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function damagedCount(race) {
  let count = 0;
  for (const rc of race.cars) {
    if (rc.damage > 0) {
      count += 1;
    }
  }
  return count;
}

function finishedCount(race) {
  let count = 0;
  for (const rc of race.cars) {
    if (rc.finished) {
      count += 1;
    }
  }
  return count;
}

function statsLine(race) {
  const vals = progressValues(race);
  const total = totalOf(vals);
  let top = 0;
  let low = 0;
  if (vals.length > 0) {
    top = vals[0];
    low = vals[0];
    for (const v of vals) {
      if (v > top) {
        top = v;
      }
      if (v < low) {
        low = v;
      }
    }
  }
  const parts = [
    "STATS",
    race.rid,
    String(total),
    String(floorMean(vals)),
    String(medianValue(vals)),
    String(top),
    String(low),
    String(damagedCount(race)),
    String(finishedCount(race)),
  ];
  return parts.join(" ");
}

module.exports = { progressValues, totalOf, floorMean, medianValue, damagedCount, finishedCount, statsLine };
