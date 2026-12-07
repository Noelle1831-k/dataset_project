"use strict";

const L = require("./lexer");
const D = require("./domain");
const { allNinjas } = require("./registry");

function mean(values) {
  if (values.length === 0) return 0;
  const total = values.reduce(function (sum, value) {
    return sum + value;
  }, 0);
  return Math.floor(total / values.length);
}

function median(values) {
  const ordered = values.slice().sort(function (left, right) {
    return left - right;
  });
  const count = ordered.length;
  if (count === 0) return 0;
  if (count % 2 === 1) return ordered[Math.floor(count / 2)];
  const low = ordered[Math.floor(count / 2) - 1];
  const high = ordered[Math.floor(count / 2)];
  return Math.floor((low + high) / 2);
}

function percentile90(values) {
  const ordered = values.slice().sort(function (left, right) {
    return left - right;
  });
  const count = ordered.length;
  if (count === 0) return 0;
  return ordered[Math.min(count - 1, Math.floor(count * 9 / 10))];
}

function summarize(ninjas) {
  const hps = ninjas.map(function (ninja) {
    return ninja.hp;
  });
  return {
    count: ninjas.length,
    meanHp: mean(hps),
    medianHp: median(hps),
    p90Hp: percentile90(hps),
    maxHp: hps.length === 0 ? 0 : Math.max.apply(null, hps),
    minHp: hps.length === 0 ? 0 : Math.min.apply(null, hps),
    totalWins: ninjas.reduce(function (sum, ninja) {
      return sum + ninja.wins;
    }, 0)
  };
}

function renderReport(stats) {
  return "REPORT count=" + stats.count + " mean_hp=" + stats.meanHp +
    " median_hp=" + stats.medianHp + " p90_hp=" + stats.p90Hp +
    " max_hp=" + stats.maxHp + " min_hp=" + stats.minHp +
    " total_wins=" + stats.totalWins;
}

function evaluateMetrics(registry, pairs) {
  L.requirePairs(pairs, ["style"], []);
  const style = pairs.style === undefined ? null : L.decodeChoice(pairs.style, D.STYLES);
  const ninjas = allNinjas(registry).filter(function (ninja) {
    return style === null || ninja.style === style;
  });
  return [renderReport(summarize(ninjas))];
}

module.exports = { mean, median, percentile90, summarize, renderReport, evaluateMetrics };
