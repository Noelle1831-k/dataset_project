"use strict";

const TYPE_NAMES = ["HAB", "MINE", "SOLAR", "FARM", "LAB"];
const TYPE_ORDER = [0, 1, 2, 3, 4];
const MAX_STRUCTURES = 128;
const MAX_RESOURCE = 999999;
const MAX_LEVEL = 5;

const PLANETS = {
  TERRA: { capacityBonus: 2, mineBonus: 0, solarBonus: 0, farmBonus: 1,
           metal: 90, energy: 80, food: 50, science: 0, pop: 4 },
  MARS: { capacityBonus: 1, mineBonus: 1, solarBonus: 0, farmBonus: 0,
          metal: 100, energy: 70, food: 40, science: 0, pop: 3 },
  EUROPA: { capacityBonus: 0, mineBonus: 0, solarBonus: 1, farmBonus: 0,
            metal: 80, energy: 100, food: 45, science: 0, pop: 3 }
};

const COSTS = [
  [20, 10, 5, 0],
  [10, 15, 0, 0],
  [15, 5, 0, 0],
  [5, 10, 0, 0],
  [25, 20, 5, 0]
];

function createState(planet) {
  const config = PLANETS[planet];
  return {
    initialized: true,
    planet: planet,
    tick: 0,
    pop: config.pop,
    metal: config.metal,
    energy: config.energy,
    food: config.food,
    science: config.science,
    alerts: 0,
    nextId: 2,
    structures: [{ id: 1, type: 0, level: 2 }]
  };
}

function cloneState(state) {
  return {
    initialized: state.initialized,
    planet: state.planet,
    tick: state.tick,
    pop: state.pop,
    metal: state.metal,
    energy: state.energy,
    food: state.food,
    science: state.science,
    alerts: state.alerts,
    nextId: state.nextId,
    structures: state.structures.map((item) => ({ id: item.id, type: item.type, level: item.level }))
  };
}

function planetConfig(name) {
  return PLANETS[name];
}

function baseCost(typeId) {
  return COSTS[typeId];
}

function typeName(typeId) {
  return TYPE_NAMES[typeId];
}

function findStructure(state, structureId) {
  for (let index = 0; index < state.structures.length; index += 1) {
    if (state.structures[index].id === structureId) {
      return state.structures[index];
    }
  }
  return null;
}

function totalCapacity(state) {
  let capacity = planetConfig(state.planet).capacityBonus;
  for (const item of state.structures) {
    if (item.type === 0) {
      capacity += 4 * item.level;
    }
  }
  return capacity;
}

function clamp(value) {
  if (value > MAX_RESOURCE) {
    return MAX_RESOURCE;
  }
  if (value < 0) {
    return 0;
  }
  return value;
}

module.exports = {
  TYPE_NAMES, TYPE_ORDER, MAX_STRUCTURES, MAX_RESOURCE, MAX_LEVEL,
  PLANETS, COSTS, createState, cloneState, planetConfig, baseCost,
  typeName, findStructure, totalCapacity, clamp
};
