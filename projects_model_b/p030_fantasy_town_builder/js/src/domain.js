"use strict";

const TYPE_INFO = {
  shop: [180, 80, 60, 40],
  tavern: [150, 50, 100, 35],
  tower: [220, 180, 140, 55],
  park: [100, 40, 120, 30],
  shrine: [260, 200, 80, 50],
};
const TYPE_NAMES = ["shop", "tavern", "tower", "park", "shrine"];
const MAX_TIER = 3;
const GRID_LIMIT = 20;
const DEFAULT_STATE = [1200, 900, 800, 20, 5000];

function buildCost(type, tier) {
  const base = TYPE_INFO[type];
  return [base[0] * tier, base[1] * tier, base[2] * tier];
}

function upgradeCost(type, nextTier) {
  const base = TYPE_INFO[type];
  return [
    Math.floor(base[0] * nextTier / 2),
    Math.floor(base[1] * nextTier / 2),
    Math.floor(base[2] * nextTier / 2),
  ];
}

function makeBuilding(id, type, tier, x, y, tick, invested) {
  return {
    id, type, tier, x, y, builtTick: tick,
    investedGold: invested[0], investedMana: invested[1], investedWood: invested[2],
  };
}

function buildingValue(building) {
  const base = TYPE_INFO[building.type][3];
  return building.tier * 100 + base + Math.floor((building.x + building.y) / 2);
}

function buildingUpkeep(building) {
  return [building.tier * 3 + 2, building.tier * 2 + 1];
}

function productionRates(building) {
  const tier = building.tier;
  const table = {
    shop: [12, 2, 0, 0], tavern: [8, 0, 2, 15], tower: [0, 6, 0, 0],
    park: [3, 0, 5, 25], shrine: [2, 10, 0, 10],
  };
  return table[building.type].map((value) => value * tier);
}

function populationCapacity(buildings) {
  let capacity = 24;
  for (const item of buildings) {
    if (item.type === "shop" || item.type === "tavern" || item.type === "park") {
      capacity += item.tier * 4;
    }
  }
  return capacity;
}

function prosperity(state, buildings) {
  const stock = Math.floor((state.gold + state.mana + state.wood) / 2);
  let values = 0;
  for (const item of buildings) {
    values += buildingValue(item) * 3;
  }
  return stock + state.population * 20 + Math.floor(state.happiness / 10) + values;
}

module.exports = {
  TYPE_INFO, TYPE_NAMES, MAX_TIER, GRID_LIMIT, DEFAULT_STATE, buildCost,
  upgradeCost, makeBuilding, buildingValue, buildingUpkeep, productionRates,
  populationCapacity, prosperity,
};
