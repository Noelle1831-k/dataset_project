"use strict";
// Predicate filtering and deterministic power ranking.
const { powerOf } = require("./domain");

function rankCompare(left, right) {
  const powerDelta = powerOf(right) - powerOf(left);
  if (powerDelta !== 0) {
    return powerDelta;
  }
  return left.ident - right.ident;
}

function activeSorted(registry) {
  const rows = registry.activeEntries();
  rows.sort(rankCompare);
  return rows;
}

function filterEntries(registry, terrain, minimumPower) {
  return activeSorted(registry).filter(
    (entity) => entity.terrain === terrain && powerOf(entity) >= minimumPower);
}

function leaderboardEntries(registry, limit) {
  return activeSorted(registry).slice(0, limit);
}

function sortedPowers(entities) {
  return entities.map((entity) => powerOf(entity)).sort((a, b) => a - b);
}

function strongest(entities) {
  if (entities.length === 0) {
    return undefined;
  }
  return entities.reduce(
    (best, entity) => (rankCompare(entity, best) < 0 ? entity : best));
}

module.exports = {
  rankCompare, activeSorted, filterEntries, leaderboardEntries,
  sortedPowers, strongest,
};
