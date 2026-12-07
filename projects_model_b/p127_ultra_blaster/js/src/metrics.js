/* Integer-only fleet statistics and canonical output rendering. */
"use strict";

const domain = require("./domain");

function evaluateMetrics(enemies) {
  const hulls = enemies.filter((enemy) => enemy.hull > 0).map((enemy) => enemy.hull);
  const threats = enemies.map((enemy) => enemy.threat).sort((left, right) => left - right);
  const bounties = enemies.map((enemy) => enemy.bounty);
  const total = enemies.length;
  let meanHull = 0;
  if (hulls.length > 0) {
    meanHull = Math.floor(hulls.reduce((sum, value) => sum + value, 0) / hulls.length);
  }
  let medianHull = 0;
  if (hulls.length > 0) {
    const sorted = hulls.slice().sort((left, right) => left - right);
    const middle = Math.floor(hulls.length / 2);
    medianHull = hulls.length % 2 === 1
      ? sorted[middle]
      : Math.floor((sorted[middle - 1] + sorted[middle]) / 2);
  }
  let p90Threat = 0;
  if (threats.length > 0) {
    const rank = Math.floor((9 * threats.length + 9) / 10);
    p90Threat = threats[Math.max(0, rank - 1)];
  }
  let outliers = 0;
  if (meanHull > 0) {
    for (const hull of hulls) {
      if (hull > meanHull * 2) {
        outliers += 1;
      }
    }
  }
  return {
    total,
    alive: hulls.length,
    destroyed: total - hulls.length,
    meanHull,
    medianHull,
    p90Threat,
    maxThreat: threats.length > 0 ? threats[threats.length - 1] : 0,
    meanBounty: total > 0 ? Math.floor(bounties.reduce((sum, value) => sum + value, 0) / total) : 0,
    outliers,
  };
}

function renderHeader(world, metrics, matched, shown) {
  return "OK REPORT callsign=" + world.callsign + " tick=" + world.tick
    + " score=" + world.score + " hull=" + world.hull + " shield=" + world.shield
    + " energy=" + world.energy + " credits=" + world.credits
    + " total=" + metrics.total + " alive=" + metrics.alive
    + " destroyed=" + metrics.destroyed + " match=" + matched + " shown=" + shown
    + " mean_hull=" + metrics.meanHull + " median_hull=" + metrics.medianHull
    + " p90_threat=" + metrics.p90Threat + " max_threat=" + metrics.maxThreat
    + " mean_bounty=" + metrics.meanBounty + " outliers=" + metrics.outliers;
}

function renderRow(enemy) {
  return "ROW id=" + enemy.id + " hull=" + enemy.hull + " threat=" + enemy.threat
    + " bounty=" + enemy.bounty + " state=" + domain.enemyState(enemy);
}

module.exports = { evaluateMetrics, renderHeader, renderRow };
