"use strict";
// Colony entities, planet tables, and pure integer domain calculations.

const PLANETS = {
  luna: { bonus: 5, mineral: 2 },
  mars: { bonus: 10, mineral: 3 },
  europa: { bonus: 15, mineral: 4 },
};
const STRUCTURES = {
  habitat: { credits: 50, minerals: 10 },
  farm: { credits: 40, minerals: 10 },
  extractor: { credits: 60, minerals: 15 },
  lab: { credits: 70, minerals: 20 },
  solar: { credits: 30, minerals: 5 },
};
const MAX_LEVEL = 5;
const BASE_CAPACITY = 80;

function createColony(id, planet) {
  return {
    id,
    planet,
    tick: 0,
    pop: 20,
    credits: 220,
    minerals: 120,
    food: 60,
    oxygen: 40,
    research: 0,
    structures: [],
  };
}

function cloneColony(colony) {
  return {
    id: colony.id,
    planet: colony.planet,
    tick: colony.tick,
    pop: colony.pop,
    credits: colony.credits,
    minerals: colony.minerals,
    food: colony.food,
    oxygen: colony.oxygen,
    research: colony.research,
    structures: colony.structures.map((entry) => ({
      type: entry.type,
      level: entry.level,
    })),
  };
}

function structureLevel(colony, kind) {
  const entry = colony.structures.find((item) => item.type === kind);
  return entry === undefined ? 0 : entry.level;
}

function colonyCapacity(colony) {
  return BASE_CAPACITY + structureLevel(colony, "habitat") * 50;
}

function floorDiv(value, divisor) {
  return Math.floor(value / divisor);
}

function colonyScore(colony) {
  const levels = colony.structures.reduce((total, entry) => total + entry.level, 0);
  return colony.pop * 5
    + floorDiv(colony.credits, 10)
    + floorDiv(colony.minerals, 4)
    + floorDiv(colony.food, 5)
    + floorDiv(colony.oxygen, 5)
    + colony.research * 3
    + levels * 20
    + PLANETS[colony.planet].bonus;
}

function invariantsHold(colony) {
  const lowest = Math.min(
    colony.pop, colony.credits, colony.minerals,
    colony.food, colony.oxygen, colony.research,
  );
  if (lowest < 0) {
    return false;
  }
  return colony.structures.every((entry) => entry.level > 0 && entry.level <= MAX_LEVEL);
}

module.exports = {
  PLANETS,
  STRUCTURES,
  MAX_LEVEL,
  createColony,
  cloneColony,
  structureLevel,
  colonyCapacity,
  colonyScore,
  invariantsHold,
};
