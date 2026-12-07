"use strict";

const { buildingScore } = require("./domain");

function filterBuildings(registry, kind = undefined, minLevel = 1) {
  const matches = Object.values(registry.state.buildings).filter((item) => {
    if (kind !== undefined && item.type !== kind) return false;
    return item.level >= minLevel;
  });
  matches.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return matches;
}

function rankBuildings(registry, top = 3) {
  const items = Object.values(registry.state.buildings);
  items.sort((left, right) => {
    const spread = buildingScore(right) - buildingScore(left);
    if (spread !== 0) return spread;
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return items.slice(0, top);
}

function rangeScan(registry, lowLevel, highLevel) {
  return registry.ordered().filter((item) => item.level >= lowLevel && item.level <= highLevel);
}

module.exports = { filterBuildings, rankBuildings, rangeScan };
