"use strict";
// Campaign rollups and canonical output renderers.
const domain = require("./domain");
const search = require("./search");

function ownedSummary(registry) {
  const owned = registry.owned();
  let totalValue = 0;
  let totalPower = 0;
  for (const territory of owned) {
    totalValue += territory.value;
    totalPower += domain.territoryPower(territory);
  }
  return {
    owned: owned.length,
    value: totalValue,
    power: totalPower,
    average: owned.length ? Math.floor(totalValue / owned.length) : 0,
  };
}

function reportLines(registry, empire) {
  const stats = ownedSummary(registry);
  const first = `REPORT TURN=${empire.turn} GOLD=${empire.gold} TROOPS=${empire.troops} ` +
    `CAPACITY=${empire.capacity} OWNED=${stats.owned} CAPTURED=${empire.captured} ` +
    `VALUE=${stats.value} POWER=${stats.power} AVERAGE=${stats.average}`;
  const lines = [first];
  for (const territory of search.leaderboard(registry, 3)) {
    lines.push(`RANK id=${territory.tid} value=${territory.value} ` +
      `defense=${territory.defense} terrain=${territory.terrain}`);
  }
  return lines;
}

module.exports = { ownedSummary, reportLines };
