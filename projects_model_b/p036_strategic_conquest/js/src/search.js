"use strict";

const { provinceStatus } = require("./domain");

function matchesProvince(province, filters) {
  if (filters.owner !== undefined && province.owner !== filters.owner) return false;
  if (filters.terrain !== undefined && province.terrain !== filters.terrain) return false;
  if (filters.status !== undefined && provinceStatus(province) !== filters.status) return false;
  if (filters.minGarrison !== undefined && province.garrison < filters.minGarrison) return false;
  return true;
}

function filterProvinces(registry, filters) {
  return Object.values(registry.snapshot().provinces)
    .filter((province) => matchesProvince(province, filters))
    .sort((left, right) => left.index - right.index);
}

function collectRankings(registry) {
  const rankings = [];
  for (const owner of registry.ownerNames()) {
    const provinces = registry.snapshot().provinces;
    const owned = Object.values(provinces).filter((province) => province.owner === owner);
    const armies = Object.values(registry.snapshot().armies).filter((army) => army.owner === owner);
    const valueSum = owned.reduce((sum, province) => sum + province.value, 0);
    const strengthSum = armies.reduce((sum, army) => sum + army.strength, 0);
    rankings.push({
      owner,
      score: valueSum * 10 + strengthSum * 3 + owned.length * 2,
      provinces: owned.length,
      armies: armies.length,
      strength: strengthSum,
      garrison: owned.reduce((sum, province) => sum + province.garrison, 0),
    });
  }
  rankings.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.owner < right.owner) return -1;
    return left.owner > right.owner ? 1 : 0;
  });
  return rankings;
}

function applyTop(rankings, top) {
  return top === 0 ? rankings : rankings.slice(0, top);
}

module.exports = { matchesProvince, filterProvinces, collectRankings, applyTop };
