"use strict";

const OWNER_PLAYER = "PLAYER";
const OWNER_ENEMY = "ENEMY";
const OWNER_NEUTRAL = "NEUTRAL";
const OWNERS = [OWNER_PLAYER, OWNER_ENEMY, OWNER_NEUTRAL];

const TERRAINS = { PLAINS: 100, HILLS: 120, FOREST: 110, DESERT: 90, MOUNTAIN: 140 };
const WORLD = [
  ["T1", "Alderan", "PLAINS", OWNER_PLAYER, 12, 2, 5],
  ["T2", "Bastion", "HILLS", OWNER_PLAYER, 8, 1, 4],
  ["T3", "Cinder", "FOREST", OWNER_PLAYER, 6, 0, 3],
  ["T4", "Dune", "DESERT", OWNER_ENEMY, 5, 1, 2],
  ["T5", "Everpeak", "MOUNTAIN", OWNER_ENEMY, 9, 3, 6],
  ["T6", "Frostmoor", "FOREST", OWNER_ENEMY, 4, 0, 3],
  ["T7", "Granite", "HILLS", OWNER_ENEMY, 7, 2, 4],
  ["T8", "Haven", "PLAINS", OWNER_ENEMY, 6, 1, 5],
  ["T9", "Ironhold", "MOUNTAIN", OWNER_ENEMY, 10, 4, 7],
  ["T10", "Juniper", "FOREST", OWNER_NEUTRAL, 3, 0, 3],
  ["T11", "Karst", "DESERT", OWNER_NEUTRAL, 2, 0, 2],
  ["T12", "Lowmoor", "PLAINS", OWNER_NEUTRAL, 4, 1, 4],
];
const CAPITAL = "T1";

function toTerritory(row) {
  return {
    tid: row[0], name: row[1], terrain: row[2], owner: row[3],
    troops: row[4], fort: row[5], resource: row[6],
  };
}

function cloneTerritory(territory) {
  return {
    tid: territory.tid, name: territory.name, terrain: territory.terrain,
    owner: territory.owner, troops: territory.troops, fort: territory.fort,
    resource: territory.resource,
  };
}

function buildWorld() {
  return WORLD.map(toTerritory);
}

function terrainDef(terrain) {
  return Object.prototype.hasOwnProperty.call(TERRAINS, terrain) ? TERRAINS[terrain] : 100;
}

function capacity(territory) {
  return territory.resource * 5 + 10;
}

function powerOf(territory) {
  return territory.troops * 2 + territory.fort * 3 + territory.resource * 5;
}

function validateTerritory(territory) {
  return Object.prototype.hasOwnProperty.call(TERRAINS, territory.terrain)
    && OWNERS.includes(territory.owner)
    && territory.troops >= 0
    && territory.fort >= 0 && territory.fort <= 10
    && territory.resource >= 1 && territory.resource <= 9;
}

module.exports = {
  OWNER_PLAYER, OWNER_ENEMY, OWNER_NEUTRAL, OWNERS, TERRAINS, WORLD, CAPITAL,
  buildWorld, cloneTerritory, terrainDef, capacity, powerOf, validateTerritory,
};
