"use strict";

const STATUS_ACTIVE = "ACTIVE";
const STATUS_FALLEN = "FALLEN";
const RESOURCE_CAP = 999999;
const BUILD_CAP = 200;
const UNIT_CAP = 5000;
const KINDS = ["FARM", "MINE", "BARRACKS", "WALL"];
const UNITS = ["SPEAR", "ARCHER", "KNIGHT"];
const TERRAINS = ["PLAIN", "FOREST", "HILL", "FORTRESS"];

const BUILD_COST = {
  FARM: [50, 30, 0],
  MINE: [80, 50, 20],
  BARRACKS: [120, 80, 40],
  WALL: [100, 40, 90],
};
const UNIT_COST = {
  SPEAR: [20, 10, 0],
  ARCHER: [35, 25, 0],
  KNIGHT: [60, 20, 15],
};
const BUILD_FIELD = {
  FARM: "farms",
  MINE: "mines",
  BARRACKS: "barracks",
  WALL: "walls",
};
const UNIT_FIELD = { SPEAR: "spear", ARCHER: "archer", KNIGHT: "knight" };
const BUILD_WEIGHT = { FARM: 10, MINE: 15, BARRACKS: 20, WALL: 25 };
const TERRAIN_BP = {
  PLAIN: [11000, 9000],
  FOREST: [9000, 11000],
  HILL: [8500, 12000],
  FORTRESS: [7500, 13000],
};

function makeKingdom(name, gold, wood, stone) {
  return {
    name,
    gold,
    wood,
    stone,
    farms: 0,
    mines: 0,
    barracks: 0,
    walls: 0,
    spear: 0,
    archer: 0,
    knight: 0,
    raidsWon: 0,
    raidsLost: 0,
    status: STATUS_ACTIVE,
  };
}

function totalTroops(kingdom) {
  return kingdom.spear + kingdom.archer + kingdom.knight;
}

function power(kingdom) {
  let score = 0;
  for (const kind of KINDS) {
    score += BUILD_WEIGHT[kind] * kingdom[BUILD_FIELD[kind]];
  }
  score += 12 * kingdom.spear + 18 * kingdom.archer + 30 * kingdom.knight;
  score += Math.floor(kingdom.gold / 100) + Math.floor(kingdom.wood / 100) + Math.floor(kingdom.stone / 100);
  return score;
}

function attackPower(kingdom) {
  return 12 * kingdom.spear + 18 * kingdom.archer + 30 * kingdom.knight + 20 * kingdom.barracks;
}

function defensePower(kingdom) {
  return 10 * kingdom.spear + 24 * kingdom.archer + 34 * kingdom.knight + 25 * kingdom.walls + 15 * kingdom.barracks;
}

function cloneKingdom(kingdom) {
  return { ...kingdom };
}

function applyLosses(kingdom, basisPoints) {
  kingdom.spear -= Math.floor(kingdom.spear * basisPoints / 10000);
  kingdom.archer -= Math.floor(kingdom.archer * basisPoints / 10000);
  kingdom.knight -= Math.floor(kingdom.knight * basisPoints / 10000);
}

function buildPrice(kind, count) {
  return BUILD_COST[kind].map((value) => value * count);
}

function recruitPrice(unit, count) {
  return UNIT_COST[unit].map((value) => value * count);
}

function scaledStrength(base, basisPoints) {
  return Math.floor(base * basisPoints / 10000);
}

module.exports = {
  STATUS_ACTIVE,
  STATUS_FALLEN,
  RESOURCE_CAP,
  BUILD_CAP,
  UNIT_CAP,
  KINDS,
  UNITS,
  TERRAINS,
  BUILD_FIELD,
  UNIT_FIELD,
  TERRAIN_BP,
  makeKingdom,
  totalTroops,
  power,
  attackPower,
  defensePower,
  cloneKingdom,
  applyLosses,
  buildPrice,
  recruitPrice,
  scaledStrength,
};
