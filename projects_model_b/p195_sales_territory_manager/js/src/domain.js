"use strict";

// Domain builders keep field validity and canonical rendering in one place.
const { validIdent, validName, normalizeRegion } = require("./lexer");

function createRepresentative(repId, name, region, quota) {
  const regionCode = normalizeRegion(region);
  if (!validIdent(repId) || !validName(name) || regionCode === null) {
    return null;
  }
  if (!Number.isInteger(quota) || quota < 0 || quota > 100000000) {
    return null;
  }
  return { repId, name, region: regionCode, quota };
}

function createTerritory(territoryId, repId, region, potential, target, actual) {
  const regionCode = normalizeRegion(region);
  if (!validIdent(territoryId) || !validIdent(repId) || regionCode === null) {
    return null;
  }
  if (!Number.isInteger(potential) || !Number.isInteger(target) || !Number.isInteger(actual)) {
    return null;
  }
  if (potential < 0 || target < 1 || actual < 0) {
    return null;
  }
  if (potential > 100000000 || target > 100000000 || actual > 100000000) {
    return null;
  }
  return { territoryId, repId, region: regionCode, potential, target, actual, status: "active" };
}

function copyTerritory(territory) {
  return Object.assign({}, territory);
}

function territoryScore(territory) {
  return Math.floor((territory.actual * 10000) / territory.target);
}

function canonicalTerritory(territory) {
  return [
    territory.territoryId,
    territory.repId,
    territory.region,
    territory.potential,
    territory.target,
    territory.actual,
    territory.status,
    territoryScore(territory),
  ].join(" ");
}

module.exports = {
  createRepresentative,
  createTerritory,
  copyTerritory,
  territoryScore,
  canonicalTerritory,
};
