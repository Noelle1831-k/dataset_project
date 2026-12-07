"use strict";

const BUILDING_ORDER = ["FARM", "MINE", "LUMBER", "MARKET", "BARRACK"];
const UNIT_ORDER = ["SPEAR", "ARCHER", "CAVALRY"];

const BUILDING_COST = {
  FARM: [10, 20],
  MINE: [15, 30],
  LUMBER: [10, 15],
  MARKET: [20, 25],
  BARRACK: [25, 40],
};

// gold, food, wood produced per tick
const BUILDING_YIELD = {
  FARM: [0, 6, 0],
  MINE: [4, 0, 0],
  LUMBER: [0, 0, 5],
  MARKET: [2, 2, 0],
  BARRACK: [0, 0, 0],
};

const BUILDING_DEFENSE = {
  FARM: 0,
  MINE: 1,
  LUMBER: 0,
  MARKET: 1,
  BARRACK: 2,
};

const UNIT_COST = {
  SPEAR: [5, 4],
  ARCHER: [8, 3],
  CAVALRY: [12, 6],
};

const UNIT_ATTACK = { SPEAR: 3, ARCHER: 5, CAVALRY: 8 };
const UNIT_UPKEEP = { SPEAR: 1, ARCHER: 1, CAVALRY: 2 };

function newEmpire(gold, food, wood) {
  const buildings = {};
  const units = {};
  for (const key of BUILDING_ORDER) {
    buildings[key] = 0;
  }
  for (const key of UNIT_ORDER) {
    units[key] = 0;
  }
  return {
    gold,
    food,
    wood,
    buildings,
    units,
    turn: 0,
    raids: 0,
    wins: 0,
    deserters: 0,
  };
}

function capture(emp) {
  const bcounts = BUILDING_ORDER.map((key) => emp.buildings[key]);
  const ucounts = UNIT_ORDER.map((key) => emp.units[key]);
  return {
    gold: emp.gold,
    food: emp.food,
    wood: emp.wood,
    bcounts,
    ucounts,
    turn: emp.turn,
    raids: emp.raids,
    wins: emp.wins,
    deserters: emp.deserters,
  };
}

function restore(emp, snap) {
  emp.gold = snap.gold;
  emp.food = snap.food;
  emp.wood = snap.wood;
  BUILDING_ORDER.forEach((key, i) => {
    emp.buildings[key] = snap.bcounts[i];
  });
  UNIT_ORDER.forEach((key, i) => {
    emp.units[key] = snap.ucounts[i];
  });
  emp.turn = snap.turn;
  emp.raids = snap.raids;
  emp.wins = snap.wins;
  emp.deserters = snap.deserters;
}

function totalBuildings(emp) {
  let total = 0;
  for (const key of BUILDING_ORDER) {
    total += emp.buildings[key];
  }
  return total;
}

function totalUnits(emp) {
  let total = 0;
  for (const key of UNIT_ORDER) {
    total += emp.units[key];
  }
  return total;
}

module.exports = {
  BUILDING_ORDER,
  UNIT_ORDER,
  BUILDING_COST,
  BUILDING_YIELD,
  BUILDING_DEFENSE,
  UNIT_COST,
  UNIT_ATTACK,
  UNIT_UPKEEP,
  newEmpire,
  capture,
  restore,
  totalBuildings,
  totalUnits,
};
