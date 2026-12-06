"use strict";

const UNIT_NAMES = ["infantry", "archer", "cavalry", "siege"];
const UNIT_ATK = [3, 4, 6, 9];
const UNIT_COST = [
  [2, 1, 0, 0],
  [3, 1, 1, 0],
  [5, 3, 0, 0],
  [8, 0, 4, 2],
];
const BUILD_NAMES = ["farm", "barracks", "market", "quarry", "wall"];
const BUILD_COST = [
  [0, 0, 10, 5],
  [0, 0, 15, 10],
  [10, 0, 20, 0],
  [0, 0, 12, 8],
  [0, 0, 5, 20],
];
const BUILD_SCORE = [4, 6, 5, 4, 8];

function makeKingdom(kid) {
  return {
    kid,
    gold: 0,
    food: 0,
    wood: 0,
    stone: 0,
    army: [0, 0, 0, 0],
    buildings: [0, 0, 0, 0, 0],
    lands: 1,
    terrain: 0,
    vassal: false,
  };
}

function createApp() {
  return { kingdoms: [], tick: 0, initialized: false, history: [] };
}

function resetWorld(app, gold, food, wood, stone) {
  const player = makeKingdom("p");
  player.gold = gold;
  player.food = food;
  player.wood = wood;
  player.stone = stone;
  const kingdoms = [player];
  for (let index = 1; index < 6; index += 1) {
    const rival = makeKingdom("k" + index);
    rival.gold = Math.floor((gold * index) / 10) + 50;
    rival.food = Math.floor((food * index) / 10) + 40;
    rival.wood = Math.floor((wood * index) / 10) + 30;
    rival.stone = Math.floor((stone * index) / 10) + 20;
    rival.army = [20 + 10 * index, 10 + 5 * index, 5 + 2 * index, index];
    rival.buildings = [index, index, index, index, index];
    rival.terrain = index % 3;
    kingdoms.push(rival);
  }
  app.kingdoms = kingdoms;
  app.tick = 0;
  app.initialized = true;
}

function kingdomById(app, kid) {
  for (const kingdom of app.kingdoms) {
    if (kingdom.kid === kid) {
      return kingdom;
    }
  }
  return null;
}

function armyTotal(kingdom) {
  let total = 0;
  for (const count of kingdom.army) {
    total += count;
  }
  return total;
}

function buildingTotal(kingdom) {
  let total = 0;
  for (const count of kingdom.buildings) {
    total += count;
  }
  return total;
}

function resourceTotal(kingdom) {
  return kingdom.gold + kingdom.food + kingdom.wood + kingdom.stone;
}

function armyPoints(kingdom) {
  let total = 0;
  for (let index = 0; index < 4; index += 1) {
    total += kingdom.army[index] * UNIT_ATK[index];
  }
  return total;
}

module.exports = {
  UNIT_NAMES,
  UNIT_ATK,
  UNIT_COST,
  BUILD_NAMES,
  BUILD_COST,
  BUILD_SCORE,
  makeKingdom,
  createApp,
  resetWorld,
  kingdomById,
  armyTotal,
  buildingTotal,
  resourceTotal,
  armyPoints,
};
