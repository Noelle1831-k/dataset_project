"use strict";

// Statistical rollups and canonical text formatters.
const domain = require("./domain");

function meanLevelX100(buildings) {
  let total = 0;
  for (const building of buildings) total += building.level * 100;
  return buildings.length === 0 ? 0 : Math.floor(total / buildings.length);
}

function medianLevelX100(buildings) {
  const levels = buildings.map((building) => building.level).sort((a, b) => a - b);
  if (levels.length === 0) return 0;
  const middle = Math.floor(levels.length / 2);
  if (levels.length % 2 === 1) return levels[middle] * 100;
  return (levels[middle - 1] + levels[middle]) * 50;
}

function levelSpread(buildings) {
  if (buildings.length === 0) return 0;
  const levels = buildings.map((building) => building.level);
  return Math.max(...levels) - Math.min(...levels);
}

function utilizationX100(population, capacity) {
  if (capacity <= 0) return 0;
  return Math.min(100, Math.max(0, Math.floor(population * 100 / capacity)));
}

function districtScore(row) {
  return row.tax * 4 + row.capacity + row.jobs * 2 - row.upkeep * 3;
}

function renderSummary(registry) {
  const state = registry.raw();
  const totals = registry.totals();
  const lots = registry.ordered();
  const counts = registry.kindCounts();
  const city = `CITY tick=${state.tick} treasury=${state.treasury}` +
    ` population=${state.population} happiness=${state.happiness}` +
    ` buildings=${lots.length} capacity=${totals.capacity} jobs=${totals.jobs}` +
    ` revenue=${totals.tax} upkeep=${totals.upkeep}`;
  const stats = `METRICS mean_level_x100=${meanLevelX100(lots)}` +
    ` median_level_x100=${medianLevelX100(lots)}` +
    ` utilization_x100=${utilizationX100(state.population, totals.capacity)}` +
    ` level_spread=${levelSpread(lots)}`;
  const kinds = "KINDS " + domain.KIND_ORDER
    .map((kind) => `${kind}=${counts[kind]}`).join(" ");
  return [city, stats, kinds];
}

function renderRow(building) {
  return `ROW id=${building.ident} kind=${building.kind}` +
    ` district=${building.district} level=${building.level}` +
    ` capacity=${domain.buildingCapacity(building)}` +
    ` jobs=${domain.buildingJobs(building)}` +
    ` tax=${domain.buildingTax(building)}` +
    ` upkeep=${domain.buildingUpkeep(building)}`;
}

function renderRank(position, row) {
  return `RANK pos=${position} district=${row.district}` +
    ` buildings=${row.buildings} capacity=${row.capacity}` +
    ` jobs=${row.jobs} tax=${row.tax} upkeep=${row.upkeep} score=${row.score}`;
}

module.exports = {
  meanLevelX100, medianLevelX100, levelSpread, utilizationX100,
  districtScore, renderSummary, renderRow, renderRank,
};
