"use strict";

const { attainmentBps, territoryScore } = require("./domain");

function matchesFilters(entity, filters) {
  if (filters.region !== undefined && entity.region !== filters.region) return false;
  if (filters.segment !== undefined && entity.segment !== filters.segment) return false;
  if (filters.product !== undefined && entity.product !== filters.product) return false;
  if (filters.minScore !== undefined && territoryScore(entity) < filters.minScore) return false;
  return true;
}

function compareRanked(left, right) {
  const scoreDelta = territoryScore(right) - territoryScore(left);
  if (scoreDelta !== 0) return scoreDelta;
  const attDelta = attainmentBps(right) - attainmentBps(left);
  if (attDelta !== 0) return attDelta;
  const revenueDelta = right.revenue - left.revenue;
  if (revenueDelta !== 0) return revenueDelta;
  return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
}

function rankEntities(registry, filters, limit) {
  return registry.entities()
    .filter((entity) => matchesFilters(entity, filters))
    .sort(compareRanked)
    .slice(0, limit);
}

function renderLeaderboard(rows) {
  const lines = [`OK LEADERBOARD N=${rows.length}`];
  rows.forEach((entity, index) => {
    lines.push(`RANK=${index + 1} ID=${entity.id} SCORE=${territoryScore(entity)} `
      + `ATTAINMENT_BPS=${attainmentBps(entity)} REVENUE=${entity.revenue} `
      + `CUSTOMERS=${entity.customers} SHARE=${entity.share}`);
  });
  return lines.join("\n");
}

module.exports = {
  matchesFilters, compareRanked, rankEntities, renderLeaderboard,
};
