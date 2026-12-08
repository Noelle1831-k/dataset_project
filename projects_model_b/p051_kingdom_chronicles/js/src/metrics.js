"use strict";

const { holdingsOf, scoreOf } = require("./domain");

function meanInt(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileFloor(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((ordered.length - 1) * pct / 100);
  return ordered[rank];
}

function outlierCount(values) {
  if (values.length < 3) {
    return 0;
  }
  const mean = meanInt(values);
  let spread = 0;
  for (const value of values) {
    spread += Math.abs(value - mean);
  }
  const mad = Math.floor(spread / values.length);
  if (mad === 0) {
    return 0;
  }
  let count = 0;
  for (const value of values) {
    if (Math.abs(value - mean) >= mad * 2) {
      count += 1;
    }
  }
  return count;
}

function formatKingdom(kingdom) {
  return "KINGDOM " + kingdom.kid + " " + kingdom.house + " status=" +
    kingdom.status + " gold=" + kingdom.gold + " grain=" + kingdom.grain +
    " troops=" + kingdom.troops + " score=" + scoreOf(kingdom) +
    " territories=" + holdingsOf(kingdom);
}

function formatAssets(kingdom) {
  return "ASSETS farm=" + kingdom.assets.farm + " barracks=" +
    kingdom.assets.barracks + " market=" + kingdom.assets.market +
    " wall=" + kingdom.assets.wall;
}

function stateLine(registry, journal) {
  const totals = registry.totals();
  return "STATE kingdoms=" + registry.size() + " turn=" + registry.turn +
    " journal=" + journal.size() + " gold=" + totals.gold + " troops=" +
    totals.troops;
}

function scoreLine(scores) {
  const max = scores.length === 0 ? 0 : Math.max.apply(null, scores);
  const min = scores.length === 0 ? 0 : Math.min.apply(null, scores);
  return "SCORE mean=" + meanInt(scores) + " median=" + medianInt(scores) +
    " p90=" + percentileFloor(scores, 90) + " max=" + max + " min=" + min +
    " outliers=" + outlierCount(scores);
}

function globalReport(registry, journal, scores) {
  return [
    stateLine(registry, journal),
    scoreLine(scores),
    "END REPORT kingdoms=" + registry.size(),
  ];
}

module.exports = {
  meanInt,
  medianInt,
  percentileFloor,
  outlierCount,
  formatKingdom,
  formatAssets,
  stateLine,
  scoreLine,
  globalReport,
};
