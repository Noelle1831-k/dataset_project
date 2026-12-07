"use strict";
// Domain entities, terrain multipliers, and the deterministic regional roster.
const TERRAIN_NAMES = ["plain", "forest", "hill", "mountain"];
const TERRAIN_BP = { plain: 100, forest: 150, hill: 200, mountain: 300 };
const OWNER_NAMES = ["neutral", "empire", "enemy"];
const MAX_REGIONS = 60;
const MAX_GOLD = 1000000000;
const MAX_TROOPS = 100000;
const RECRUIT_COST = 3;

function makeTerritory(tid, terrain, value, defense, owner = 0) {
  return { tid, terrain, value, defense, owner };
}

function territoryPower(territory) {
  const base = Math.floor(territory.defense * TERRAIN_BP[territory.terrain] / 100);
  return territory.owner === 2 ? base + 50 : base;
}

function ownerName(owner) {
  return OWNER_NAMES[owner];
}

function makeWorld(regions) {
  const world = [];
  for (let tid = 1; tid <= regions; tid += 1) {
    const terrain = TERRAIN_NAMES[(tid - 1) % TERRAIN_NAMES.length];
    const value = 40 + ((tid * 37) % 160);
    const defense = 20 + ((tid * 53) % 130);
    const owner = tid === 1 ? 1 : (tid % 11 === 0 ? 2 : 0);
    world.push(makeTerritory(tid, terrain, value, defense, owner));
  }
  return world;
}

function cloneTerritory(territory) {
  return makeTerritory(territory.tid, territory.terrain, territory.value,
    territory.defense, territory.owner);
}

function territoryToken(territory) {
  return `REGION id=${territory.tid} terrain=${territory.terrain} ` +
    `value=${territory.value} defense=${territory.defense} ` +
    `owner=${ownerName(territory.owner)} power=${territoryPower(territory)}`;
}

module.exports = {
  TERRAIN_NAMES, TERRAIN_BP, OWNER_NAMES, MAX_REGIONS, MAX_GOLD, MAX_TROOPS,
  RECRUIT_COST, makeTerritory, territoryPower, ownerName, makeWorld,
  cloneTerritory, territoryToken,
};
