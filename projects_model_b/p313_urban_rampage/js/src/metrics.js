"use strict";

const OUTLIER_MARGIN = 15;

function scoreList(roster) {
  return roster.map((vig) => vig.score);
}

function meanScore(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianScore(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n % 2 === 1) {
    return ordered[Math.floor(n / 2)];
  }
  return ordered[Math.floor((n - 1) / 2)];
}

function percentile(values, numerator, denominator) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let idx = Math.floor((ordered.length * numerator) / denominator);
  if (idx >= ordered.length) {
    idx = ordered.length - 1;
  }
  return ordered[idx];
}

function outlierCount(values) {
  if (values.length === 0) {
    return 0;
  }
  const limit = meanScore(values) + OUTLIER_MARGIN;
  let count = 0;
  for (let i = 0; i < values.length; i += 1) {
    if (values[i] > limit) {
      count += 1;
    }
  }
  return count;
}

function renderRollup(registry) {
  const values = scoreList(registry.all());
  const total = values.reduce((sum, value) => sum + value, 0);
  const camp = registry.campaign;
  return ["OK REPORT vigilantes=" + registry.count() + " score=" + total +
    " captures=" + registry.totalCaptures() + " heat=" + registry.totalHeat() +
    " budget=" + camp.budget + " mean=" + meanScore(values) +
    " median=" + medianScore(values) + " p90=" + percentile(values, 9, 10) +
    " outliers=" + outlierCount(values)];
}

function renderIndividual(vig) {
  return ["OK REPORT id=" + vig.vid + " skill=" + vig.skill + " stealth=" + vig.stealth +
    " weapon=" + vig.weapon + " score=" + vig.score + " captures=" + vig.captures +
    " heat=" + vig.heat + " deployments=" + vig.deployments + " status=" + require("./domain").statusOf(vig)];
}

module.exports = { OUTLIER_MARGIN, scoreList, meanScore, medianScore, percentile, outlierCount, renderRollup, renderIndividual };
