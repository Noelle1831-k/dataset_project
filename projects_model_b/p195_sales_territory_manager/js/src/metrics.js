"use strict";

// Integer statistical rollups and deterministic report rendering.
const { territoryScore, canonicalTerritory } = require("./domain");
const { compareIds } = require("./search");

function meanScore(territories) {
  if (territories.length === 0) {
    return 0;
  }
  let total = 0;
  for (const territory of territories) {
    total += territoryScore(territory);
  }
  return Math.floor(total / territories.length);
}

function medianPotential(territories) {
  if (territories.length === 0) {
    return 0;
  }
  const values = territories.map((territory) => territory.potential);
  values.sort((left, right) => left - right);
  return values[Math.floor((values.length - 1) / 2)];
}

function renderFilter(territories) {
  const lines = [`RESULT ${territories.length}`];
  for (const territory of territories) {
    lines.push(canonicalTerritory(territory));
  }
  let total = 0;
  for (const territory of territories) {
    total += territory.potential;
  }
  lines.push(`SUMMARY ${territories.length} mean_score=${meanScore(territories)} ` +
    `median_potential=${medianPotential(territories)} total_potential=${total}`);
  return lines;
}

function aggregate(territories) {
  const totals = new Map();
  for (const territory of territories) {
    let row = totals.get(territory.repId);
    if (row === undefined) {
      row = { rep: territory.repId, actual: 0, target: 0, potential: 0, count: 0 };
      totals.set(territory.repId, row);
    }
    row.actual += territory.actual;
    row.target += territory.target;
    row.potential += territory.potential;
    row.count += 1;
  }
  return Array.from(totals.values()).sort((left, right) => compareIds(left.rep, right.rep));
}

function leaderboard(territories, limit, metric) {
  const rows = aggregate(territories);
  for (const row of rows) {
    row.score = Math.floor((row.actual * 10000) / row.target);
  }
  rows.sort((left, right) => {
    const metricOrder = right[metric] - left[metric];
    if (metricOrder !== 0) {
      return metricOrder;
    }
    const scoreOrder = right.score - left.score;
    return scoreOrder !== 0 ? scoreOrder : compareIds(left.rep, right.rep);
  });
  const shown = rows.slice(0, limit);
  const lines = [`LEADERBOARD ${shown.length}`];
  shown.forEach((row, index) => {
    lines.push(`RANK ${index + 1} ${row.rep} ${row.score} ${row.actual} ` +
      `${row.target} ${row.potential} ${row.count}`);
  });
  return lines;
}

module.exports = { meanScore, medianPotential, renderFilter, aggregate, leaderboard };
