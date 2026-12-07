"use strict";

const storeLib = require("./store");
const ranking = require("./ranking");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort(function ascending(a, b) {
    return a - b;
  });
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return (ordered[mid - 1] + ordered[mid]) >> 1;
}

function collectStats(store) {
  const keys = storeLib.sortedIds(store);
  const items = [];
  let totalSat = 0;
  let totalBri = 0;
  let totalScore = 0;
  const hues = [];
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.items[keys[i]];
    items.push(item);
    totalSat += item.sat;
    totalBri += item.bri;
    totalScore += ranking.scoreOf(item);
    hues.push(item.hue);
  }
  const count = items.length;
  const avgSat = count ? Math.floor(totalSat / count) : 0;
  const avgBri = count ? Math.floor(totalBri / count) : 0;
  let outliers = 0;
  for (let i = 0; i < items.length; i += 1) {
    let spread = items[i].sat - avgSat;
    if (spread < 0) {
      spread = -spread;
    }
    if (spread > 250) {
      outliers += 1;
    }
  }
  let minHue = 0;
  let maxHue = 0;
  if (hues.length > 0) {
    minHue = hues[0];
    maxHue = hues[0];
    for (let i = 1; i < hues.length; i += 1) {
      if (hues[i] < minHue) {
        minHue = hues[i];
      }
      if (hues[i] > maxHue) {
        maxHue = hues[i];
      }
    }
  }
  return [
    "STAT COUNT " + count,
    "STAT AVG_SAT " + avgSat,
    "STAT AVG_BRI " + avgBri,
    "STAT MEDIAN_HUE " + medianOf(hues),
    "STAT MIN_HUE " + minHue,
    "STAT MAX_HUE " + maxHue,
    "STAT TOTAL_SCORE " + totalScore,
    "STAT OUTLIERS " + outliers
  ];
}

module.exports = { collectStats, medianOf };
