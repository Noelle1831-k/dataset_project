"use strict";

const { CATEGORIES } = require("./parser");

const MASTERED_AT = 80;

function lowerMedian(values, total) {
  if (total === 0) {
    return 0;
  }
  values.sort(function (a, b) {
    return a - b;
  });
  const mid = Math.floor(total / 2);
  if (total % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function doStats(store, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const ids = store.idsSorted();
  const total = ids.length;
  const masteries = [];
  let masterySum = 0;
  let mastered = 0;
  const catCount = [];
  const catSum = [];
  for (let i = 0; i < CATEGORIES.length; i += 1) {
    catCount.push(0);
    catSum.push(0);
  }
  for (let i = 0; i < total; i += 1) {
    const rec = store.get(ids[i]);
    masteries.push(rec.mastery);
    masterySum += rec.mastery;
    if (rec.mastery >= MASTERED_AT) {
      mastered += 1;
    }
    const slot = CATEGORIES.indexOf(rec.cat);
    catCount[slot] += 1;
    catSum[slot] += rec.mastery;
  }
  const avg = total === 0 ? 0 : Math.floor(masterySum / total);
  const median = lowerMedian(masteries, total);
  const out = [
    "TOTAL " + total,
    "MASTERED " + mastered,
    "AVG " + avg,
    "MEDIAN " + median,
  ];
  let slot = 0;
  while (slot < CATEGORIES.length) {
    const catAvg = catCount[slot] === 0 ? 0 : Math.floor(catSum[slot] / catCount[slot]);
    out.push("CAT " + CATEGORIES[slot] + " " + catCount[slot] + " " + catAvg);
    slot += 1;
  }
  return out;
}

function progressBand(mastery) {
  if (mastery >= MASTERED_AT) {
    return "mastered";
  }
  if (mastery >= 40) {
    return "familiar";
  }
  if (mastery > 0) {
    return "learning";
  }
  return "new";
}

module.exports = { MASTERED_AT, lowerMedian, doStats, progressBand };
