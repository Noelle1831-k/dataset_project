"use strict";

const METRICS = ["speed", "agility", "accuracy"];
const BANDS = ["developing", "steady", "elite"];

function buildPlayer(name, sport) {
  const metrics = {};
  for (const metric of METRICS) {
    metrics[metric] = 0;
  }
  return { name, sport, metrics };
}

function snapshot(player) {
  const copy = {};
  for (const metric of METRICS) {
    copy[metric] = player.metrics[metric];
  }
  return copy;
}

function restore(player, snap) {
  for (const metric of METRICS) {
    player.metrics[metric] = snap[metric];
  }
}

function totalScore(player) {
  let total = 0;
  for (const metric of METRICS) {
    total += player.metrics[metric];
  }
  return total;
}

function bestMetric(player) {
  let best = METRICS[0];
  for (const metric of METRICS) {
    if (player.metrics[metric] > player.metrics[best]) {
      best = metric;
    } else if (player.metrics[metric] === player.metrics[best] && metric < best) {
      best = metric;
    }
  }
  return best;
}

function performanceBand(total) {
  if (total >= 240) {
    return BANDS[2];
  }
  if (total >= 180) {
    return BANDS[1];
  }
  return BANDS[0];
}

module.exports = {
  METRICS,
  BANDS,
  buildPlayer,
  snapshot,
  restore,
  totalScore,
  bestMetric,
  performanceBand,
};
