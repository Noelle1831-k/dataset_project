"use strict";

const MAX_SLOTS = 12;
const MAX_LEVEL = 3;
const MAX_HISTORY = 32;
const BASE_POPULATION = 10;

const TYPE_NAMES = ["house", "shop", "tavern", "shrine", "park"];

const TYPE_INFO = {
  house: { gold: 40, wood: 20, mana: 0, outGold: 2, outMana: 0,
    happy: 1, housing: 3, score: 30 },
  shop: { gold: 60, wood: 15, mana: 10, outGold: 6, outMana: 0,
    happy: 0, housing: 0, score: 45 },
  tavern: { gold: 50, wood: 25, mana: 5, outGold: 4, outMana: 0,
    happy: 2, housing: 0, score: 50 },
  shrine: { gold: 30, wood: 10, mana: 30, outGold: 0, outMana: 5,
    happy: 3, housing: 0, score: 60 },
  park: { gold: 20, wood: 30, mana: 0, outGold: 0, outMana: 0,
    happy: 4, housing: 0, score: 25 },
};

function makeTown() {
  return {
    initialized: false, gold: 0, wood: 0, mana: 0, turn: 0, maxTurn: 0,
    population: BASE_POPULATION, happiness: 50,
    peakPop: BASE_POPULATION, buildings: [],
  };
}

function resetTown(town, gold, wood, mana, maxTurn) {
  town.initialized = true;
  town.gold = gold;
  town.wood = wood;
  town.mana = mana;
  town.turn = 0;
  town.maxTurn = maxTurn;
  town.population = BASE_POPULATION;
  town.happiness = 50;
  town.peakPop = BASE_POPULATION;
  town.buildings = [];
}

function cloneTown(town) {
  const copy = makeTown();
  copy.initialized = town.initialized;
  copy.gold = town.gold;
  copy.wood = town.wood;
  copy.mana = town.mana;
  copy.turn = town.turn;
  copy.maxTurn = town.maxTurn;
  copy.population = town.population;
  copy.happiness = town.happiness;
  copy.peakPop = town.peakPop;
  copy.buildings = town.buildings.map((item) => ({ ...item }));
  return copy;
}

function typeIndex(name) {
  return TYPE_NAMES.indexOf(name);
}

function typeInfo(key) {
  if (typeof key === "string") {
    return TYPE_INFO[key] || null;
  }
  return TYPE_INFO[TYPE_NAMES[key]] || null;
}

function typeAt(index) {
  return TYPE_NAMES[index] || "";
}

function findById(town, id) {
  for (const item of town.buildings) {
    if (item.id === id) {
      return item;
    }
  }
  return undefined;
}

function findBySlot(town, slot) {
  for (const item of town.buildings) {
    if (item.slot === slot) {
      return item;
    }
  }
  return undefined;
}

function capacity(town) {
  let total = BASE_POPULATION;
  for (const item of town.buildings) {
    total += typeInfo(item.type).housing * item.level;
  }
  return total;
}

function totalSpent(item) {
  const info = typeInfo(item.type);
  const factor = item.level * (item.level + 1) / 2;
  return { gold: info.gold * factor, wood: info.wood * factor,
    mana: info.mana * factor };
}

function canAfford(town, cost) {
  return town.gold >= cost.gold && town.wood >= cost.wood &&
    town.mana >= cost.mana;
}

function scaleCost(info, factor) {
  return { gold: info.gold * factor, wood: info.wood * factor,
    mana: info.mana * factor };
}

module.exports = {
  MAX_SLOTS, MAX_LEVEL, MAX_HISTORY, BASE_POPULATION, TYPE_NAMES,
  makeTown, resetTown, cloneTown, typeIndex, typeInfo, typeAt,
  findById, findBySlot, capacity, totalSpent, canAfford, scaleCost,
};
