"use strict";
// Warlord entities and exact integer domain rules.
const ATTACK_MOD = {
  PLAINS: 120, FOREST: 90, HILLS: 100, DESERT: 80, COAST: 95,
};
const DEFENSE_MOD = {
  PLAINS: 100, FOREST: 140, HILLS: 130, DESERT: 90, COAST: 110,
};
const MAX_LEVEL = 5;
const TROOP_CAPACITY = 1000;

function createWarlord(ident, name, terrain, gold, troops) {
  return {
    ident, name, terrain, gold, troops,
    level: 1, territory: 1, wins: 0, losses: 0, active: true,
  };
}

function powerOf(entity) {
  return entity.troops * entity.level
    + Math.floor(entity.gold / 2)
    + entity.territory * 100;
}

function isActive(entity) {
  return entity.active === true;
}

function snapshotOf(entity) {
  return {
    ident: entity.ident, name: entity.name, terrain: entity.terrain,
    gold: entity.gold, troops: entity.troops, level: entity.level,
    territory: entity.territory, wins: entity.wins,
    losses: entity.losses, active: entity.active,
  };
}

function restoreWarlord(state) {
  const entity = createWarlord(
    state.ident, state.name, state.terrain, state.gold, state.troops);
  entity.level = state.level;
  entity.territory = state.territory;
  entity.wins = state.wins;
  entity.losses = state.losses;
  entity.active = state.active;
  return entity;
}

function attackModifier(terrain) {
  return ATTACK_MOD[terrain];
}

function defenseModifier(terrain) {
  return DEFENSE_MOD[terrain];
}

function capacityFor(level) {
  return level * TROOP_CAPACITY;
}

function invariantsHold(entity) {
  return entity.ident > 0 && entity.gold >= 0 && entity.troops >= 0
    && entity.level >= 1 && entity.level <= MAX_LEVEL
    && entity.territory >= 0;
}

module.exports = {
  ATTACK_MOD, DEFENSE_MOD, MAX_LEVEL,
  createWarlord, powerOf, isActive, snapshotOf, restoreWarlord,
  attackModifier, defenseModifier, capacityFor, invariantsHold,
};
