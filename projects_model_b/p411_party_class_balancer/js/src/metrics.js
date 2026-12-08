"use strict";

const { scoreOf } = require("./domain");

// Canonical text renderers and non-negative integer aggregate statistics.
function basisPoints(total, count) {
  return count === 0 ? 0 : Math.floor(total * 100 / count);
}

function renderFilter(entries) {
  const lines = ["FILTER " + entries.length];
  for (const entry of entries) {
    lines.push("R " + entry.id + " " + entry.role + " " + entry.power + " "
      + entry.synergy + " " + entry.cost);
  }
  return lines;
}

function renderLeaderboard(entries) {
  const lines = ["LEADERBOARD " + entries.length];
  entries.forEach((entry, index) => {
    lines.push("L " + (index + 1) + " " + entry.id + " " + scoreOf(entry));
  });
  return lines;
}

function renderRecommendation(result) {
  if (result === null) {
    return ["ERR NO_PARTY"];
  }
  const lines = ["RECOMMEND " + result.members.length + " " + result.value
    + " " + result.cost];
  for (const entry of result.members) {
    lines.push("P " + entry.role + " " + entry.id);
  }
  return lines;
}

function renderReport(registry) {
  const items = registry.allItems();
  const counts = registry.roleCounts();
  let totalPower = 0;
  let totalSynergy = 0;
  let best = null;
  for (const entry of items) {
    totalPower += entry.power;
    totalSynergy += entry.synergy;
    if (best === null) {
      best = entry;
      continue;
    }
    const entryScore = scoreOf(entry);
    const bestScore = scoreOf(best);
    if (entryScore > bestScore || (entryScore === bestScore && entry.id < best.id)) {
      best = entry;
    }
  }
  const bestId = best === null ? "NONE" : best.id;
  const bestScore = best === null ? 0 : scoreOf(best);
  return "REPORT total=" + items.length
    + " tank=" + counts.TANK + " heal=" + counts.HEAL
    + " dps=" + counts.DPS + " support=" + counts.SUPPORT
    + " avg_power_bp=" + basisPoints(totalPower, items.length)
    + " avg_synergy_bp=" + basisPoints(totalSynergy, items.length)
    + " best=" + bestId + " best_score=" + bestScore;
}

module.exports = {
  basisPoints, renderFilter, renderLeaderboard, renderRecommendation, renderReport,
};
