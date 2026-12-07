"use strict";

const MAX_RESOURCE = 1000000000;
const MAX_ARMY = 500000;
const MAX_BUILDINGS = 24;
const MAX_LEVEL = 3;
const MAX_TURNS = 10;
const BUILD_SPECS = {
  farm: { gold: 150, food: 100, score: 30, foodYield: 40, goldYield: 0 },
  mine: { gold: 250, food: 60, score: 50, foodYield: 0, goldYield: 60 },
  barracks: { gold: 300, food: 200, score: 80, foodYield: 0, goldYield: 0 },
};

function validId(value) {
  if (!value || value.length > 8) return false;
  return /^[A-Za-z0-9_]+$/.test(value);
}

function validType(value) {
  return Object.prototype.hasOwnProperty.call(BUILD_SPECS, value);
}

function makeBuilding(buildId, kind, turn) {
  return { id: buildId, type: kind, level: 1, builtTurn: turn };
}

function buildingScore(building) {
  return BUILD_SPECS[building.type].score + building.level * 10;
}

function raidDefense(target) {
  let total = 0;
  for (const character of target) total += character.charCodeAt(0);
  return 25 + (total * 17 + target.length * 31) % 150;
}

function checkBounds(gold, food, army) {
  if (gold > MAX_RESOURCE || food > MAX_RESOURCE || army > MAX_ARMY) return "LIMIT";
  return null;
}

module.exports = {
  MAX_RESOURCE, MAX_ARMY, MAX_BUILDINGS, MAX_LEVEL, MAX_TURNS,
  BUILD_SPECS, validId, validType, makeBuilding, buildingScore, raidDefense, checkBounds,
};
