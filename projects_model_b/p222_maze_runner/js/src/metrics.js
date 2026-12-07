"use strict";

function meanOf(values) {
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return values.length === 0 ? 0 : Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileOf(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((pct * (ordered.length - 1)) / 100);
  return ordered[index];
}

function evaluateScore(registry) {
  const base = registry.stars * 120;
  let bonus = 0;
  if (registry.finished) {
    const budget = (registry.rows + registry.cols) * 4;
    bonus = registry.level * 50 + Math.max(0, budget - registry.steps * 2);
  }
  const total = Math.max(0, base + bonus - registry.steps * 3);
  return { base, bonus, total };
}

function renderState(registry) {
  const score = evaluateScore(registry);
  return [`STATE level=${registry.level} at=${registry.row},${registry.col} ` +
    `steps=${registry.steps} stars=${registry.stars}/${registry.starTotal} ` +
    `finished=${registry.finished ? 1 : 0} score=${score.total}`];
}

function renderScore(registry) {
  const score = evaluateScore(registry);
  return [`SCORE level=${registry.level} stars=${registry.stars} ` +
    `steps=${registry.steps} finished=${registry.finished ? 1 : 0} ` +
    `base=${score.base} bonus=${score.bonus} total=${score.total}`];
}

function renderStats(registry) {
  const samples = registry.collectedDistances;
  return [`STATS moves=${registry.moves} collects=${registry.collects} ` +
    `undos=${registry.undos} stars=${registry.stars} ` +
    `mean=${meanOf(samples)} median=${medianOf(samples)} ` +
    `p95=${percentileOf(samples, 95)}`];
}

module.exports = {
  meanOf, medianOf, percentileOf, evaluateScore,
  renderState, renderScore, renderStats,
};
