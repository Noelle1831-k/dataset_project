"use strict";

const MAX_RESOURCE = 2000000;
const MAX_POP = 1000000;
const BUILD_TYPES = ["farm", "barracks", "market", "wall"];
const STANCES = ["neutral", "ally", "war"];
const BUILD_COST = {
  farm: [50, 20],
  barracks: [70, 30],
  market: [60, 10],
  wall: [90, 40],
};

function clamp(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function powerOf(kingdom) {
  return kingdom.troops * 3 + Math.floor(kingdom.gold / 10) +
    Math.floor(kingdom.food / 20) + Math.floor(kingdom.pop / 5) +
    Math.floor(kingdom.stability / 2) + kingdom.wall * 5;
}

function buildKingdom(kid, name, gold, food, troops, pop) {
  return {
    kid,
    name,
    gold: clamp(gold, 0, MAX_RESOURCE),
    food: clamp(food, 0, MAX_RESOURCE),
    troops: clamp(troops, 0, MAX_RESOURCE),
    pop: clamp(pop, 1, MAX_POP),
    stability: 50,
    farm: 0,
    barracks: 0,
    market: 0,
    wall: 0,
  };
}

module.exports = {
  MAX_RESOURCE, MAX_POP, BUILD_TYPES, STANCES, BUILD_COST,
  clamp, powerOf, buildKingdom,
};
