"use strict";

const { ROLES } = require("./parser");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const arr = values.slice();
  arr.sort((left, right) => left - right);
  const n = arr.length;
  if (n % 2 === 1) {
    return arr[(n - 1) / 2];
  }
  return Math.floor((arr[n / 2 - 1] + arr[n / 2]) / 2);
}

function statsLines(store) {
  const arr = store.sortedHeroes();
  const count = arr.length;
  const lines = ["STATS " + count];
  const counts = store.roleCounts();
  for (let i = 0; i < ROLES.length; i += 1) {
    lines.push("ROLE " + ROLES[i] + " " + counts[i]);
  }
  let sumA = 0;
  let sumD = 0;
  let sumU = 0;
  const valsA = [];
  const valsD = [];
  const valsU = [];
  let best = null;
  for (let i = 0; i < arr.length; i += 1) {
    const hero = arr[i];
    sumA += hero.atk;
    sumD += hero.dfn;
    sumU += hero.util;
    valsA.push(hero.atk);
    valsD.push(hero.dfn);
    valsU.push(hero.util);
    if (best === null || hero.total() > best.total()) {
      best = hero;
    }
  }
  let avgA = 0;
  let avgD = 0;
  let avgU = 0;
  if (count > 0) {
    avgA = Math.floor(sumA / count);
    avgD = Math.floor(sumD / count);
    avgU = Math.floor(sumU / count);
  }
  lines.push("TOTAL " + sumA + " " + sumD + " " + sumU);
  lines.push("AVG " + avgA + " " + avgD + " " + avgU);
  lines.push("MEDIAN " + medianOf(valsA) + " " + medianOf(valsD) + " " + medianOf(valsU));
  if (best === null) {
    lines.push("BEST - 0");
  } else {
    lines.push("BEST " + best.hid + " " + best.total());
  }
  return lines;
}

function evalLines(info) {
  return [
    "EVAL " + info.score,
    "STAT " + info.stats,
    "COVER " + info.cover + " " + info.distinct,
    "SYN " + info.synergy,
    "PENALTY " + info.penalty
  ];
}

module.exports = { medianOf, statsLines, evalLines };
