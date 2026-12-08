"use strict";

const { unitLine } = require("./domain");

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) * percent / 100);
  return ordered[index];
}

function countOutliers(values) {
  if (values.length === 0) {
    return 0;
  }
  const ceiling = integerMean(values) + 100;
  let total = 0;
  for (const value of values) {
    if (value > ceiling) {
      total += 1;
    }
  }
  return total;
}

function winrateBasisPoints(wins, losses) {
  const games = wins + losses;
  return games === 0 ? 0 : Math.floor(wins * 10000 / games);
}

function formatUnit(unit) {
  return unitLine(unit);
}

function renderStats(units, battle) {
  const powers = units.map((unit) => unit.power);
  const active = units.filter((unit) => unit.active === 1).length;
  const mean = integerMean(powers);
  const median = medianValue(powers);
  const p90 = percentile(powers, 90);
  const low = powers.length === 0 ? 0 : Math.min(...powers);
  const high = powers.length === 0 ? 0 : Math.max(...powers);
  const outliers = countOutliers(powers);
  const rate = winrateBasisPoints(battle.wins, battle.losses);
  const summary = "STATS units=" + units.length + " active=" + active +
    " wins=" + battle.wins + " losses=" + battle.losses +
    " winrate_bp=" + rate + " total_score=" + battle.totalScore +
    " best_score=" + battle.bestScore;
  const power = "POWER mean=" + mean + " median=" + median + " p90=" + p90 +
    " min=" + low + " max=" + high + " outliers=" + outliers;
  return [summary, power];
}

module.exports = {
  integerMean,
  medianValue,
  percentile,
  countOutliers,
  winrateBasisPoints,
  formatUnit,
  renderStats,
};
