"use strict";

const KIND_DEFAULTS = {
  rocky: { fleet: 6, tech: 1 },
  gas: { fleet: 8, tech: 1 },
  ice: { fleet: 4, tech: 1 },
};
const FIELD_LIMITS = {
  resource: [0, 100],
  danger: [0, 100],
  civ: [0, 100],
  fleet: [0, 100],
  tech: [0, 20],
};
const KINDS = Object.keys(KIND_DEFAULTS);
const SEARCH_OPS = ["lt", "le", "gt", "ge", "eq"];

function createPlanet(pid, kind, resource, danger, civ) {
  const start = KIND_DEFAULTS[kind];
  return {
    pid, kind, resource, danger, civ,
    fleet: start.fleet,
    tech: start.tech,
  };
}

function clonePlanet(planet) {
  return { ...planet };
}

function resolveScore(planet) {
  return 100 + 3 * planet.resource + 2 * planet.civ
    - 2 * planet.danger + 4 * planet.fleet + 6 * planet.tech;
}

function resolveStatus(planet) {
  if (planet.danger >= 70) return "HAZARD";
  if (planet.resource >= 60 && planet.civ >= 50) return "THRIVING";
  if (planet.resource < 20 || planet.civ < 20) return "FRAGILE";
  return "STABLE";
}

function resolveField(planet, field) {
  return field === "score" ? resolveScore(planet) : planet[field];
}

function applyUpgrade(planet, field, amount) {
  const [low, high] = FIELD_LIMITS[field];
  const proposed = resolveField(planet, field) + amount;
  return proposed >= low && proposed <= high ? proposed : null;
}

module.exports = {
  KIND_DEFAULTS, FIELD_LIMITS, KINDS, SEARCH_OPS,
  createPlanet, clonePlanet, resolveScore, resolveStatus,
  resolveField, applyUpgrade,
};
