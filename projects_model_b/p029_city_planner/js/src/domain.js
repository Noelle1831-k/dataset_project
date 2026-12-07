"use strict";

// Domain constants, building factories, and integer-only transitions.
const { LexError } = require("./lexer");
const KIND_PROFILES = {
  res: { cost: 100, upgrade: 50, tax: 7, upkeep: 3, housing: 25, jobs: 0 },
  com: { cost: 160, upgrade: 80, tax: 11, upkeep: 5, housing: 0, jobs: 14 },
  ind: { cost: 220, upgrade: 110, tax: 16, upkeep: 7, housing: 0, jobs: 18 },
};
const KIND_ORDER = ["res", "com", "ind"];
const MAX_BUILDINGS = 256;
const MAX_LEVEL = 5;

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function newState(budget) {
  return {
    active: true, tick: 0, treasury: budget, population: 0,
    happiness: 50, buildings: {},
  };
}

function makeBuilding(ident, kind, district) {
  const lowered = kind.toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(KIND_PROFILES, lowered)) {
    throw new LexError("KIND");
  }
  return { ident, kind: lowered, district: district.toLowerCase(), level: 1 };
}

function cloneBuilding(building) {
  return {
    ident: building.ident, kind: building.kind,
    district: building.district, level: building.level,
  };
}

function profile(building) {
  return KIND_PROFILES[building.kind];
}

function buildingTax(building) {
  return profile(building).tax * building.level;
}

function buildingUpkeep(building) {
  return profile(building).upkeep * building.level;
}

function buildingCapacity(building) {
  return profile(building).housing * building.level;
}

function buildingJobs(building) {
  return profile(building).jobs * building.level;
}

function clamp(value, low, high) {
  return Math.min(high, Math.max(low, value));
}

function targetPopulation(capacity, jobs) {
  return capacity <= 0 ? 0 : Math.min(capacity, jobs + 5);
}

function movePopulation(current, target) {
  if (current === target) return current;
  const gap = target - current;
  const step = Math.floor((Math.abs(gap) + 7) / 8);
  return gap > 0 ? Math.min(target, current + step) : Math.max(target, current - step);
}

function happinessTarget(population, capacity, jobs) {
  let housing = 0;
  if (capacity > 0) housing = Math.min(100, Math.floor(population * 100 / capacity));
  let employment = 100;
  if (population > 0 && jobs <= 0) employment = 0;
  else if (population > 0) employment = Math.min(100, Math.floor(jobs * 100 / population));
  return clamp(25 + Math.floor(housing * 35 / 100) + Math.floor(employment * 40 / 100), 0, 100);
}

function moveHappiness(current, target) {
  if (current < target) return Math.min(target, current + 4);
  if (current > target) return Math.max(target, current - 4);
  return current;
}

module.exports = {
  KIND_PROFILES, KIND_ORDER, MAX_BUILDINGS, MAX_LEVEL, compareText,
  newState, makeBuilding, cloneBuilding, profile, buildingTax,
  buildingUpkeep, buildingCapacity, buildingJobs, clamp, targetPopulation,
  movePopulation, happinessTarget, moveHappiness,
};
