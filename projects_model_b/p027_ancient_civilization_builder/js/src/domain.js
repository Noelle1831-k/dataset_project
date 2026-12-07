"use strict";

const MAX_STRUCTURES = 48;
const MAX_LEVEL = 9;
const RES_KEYS = ["food", "wood", "stone", "gold"];
const STRUCT_TYPES = ["housing", "temple", "marketplace"];
const BASE_COST = {
  housing: { food: 10, wood: 20, stone: 5, gold: 0 },
  temple: { food: 0, wood: 15, stone: 25, gold: 10 },
  marketplace: { food: 0, wood: 30, stone: 0, gold: 15 },
};
const BASE_PROD = {
  housing: { food: 4, wood: 0, stone: 0, gold: 0 },
  temple: { food: 0, wood: 0, stone: 0, gold: 3 },
  marketplace: { food: 0, wood: 2, stone: 0, gold: 4 },
};
const CAPACITY = { housing: 10, temple: 3, marketplace: 5 };
const VALUE = { housing: 12, temple: 20, marketplace: 18 };
const ERA_NAMES = { 1: "stone", 2: "bronze", 3: "iron" };
const ERA_BP = { 1: 10000, 2: 11500, 3: 13000 };
const ERA_GATE = { 2: 250, 3: 700 };
const FAMINE_PENALTY = 10;

class DomainError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = detail;
  }
}

function floorDiv(numerator, denominator) {
  return Math.floor(numerator / denominator);
}

function clamp(value, lo, hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

function newState(era, res) {
  const state = { turn: 0, era, res: {} };
  for (const key of RES_KEYS) {
    state.res[key] = res[key] === undefined ? 0 : res[key];
  }
  state.happiness = happiness([], 0);
  return state;
}

function newStructure(id, type, level = 1) {
  return { id, type, level };
}

function eraName(era) {
  return ERA_NAMES[era] === undefined ? "stone" : ERA_NAMES[era];
}

function scaledCost(type, multiplier) {
  const base = BASE_COST[type];
  const cost = {};
  for (const key of RES_KEYS) {
    cost[key] = base[key] * multiplier;
  }
  return cost;
}

function production(st, era) {
  const base = BASE_PROD[st.type];
  const bp = ERA_BP[era] === undefined ? 10000 : ERA_BP[era];
  const gains = {};
  for (const key of RES_KEYS) {
    gains[key] = floorDiv(base[key] * st.level * bp, 10000);
  }
  return gains;
}

function outputTotal(st, era) {
  const gains = production(st, era);
  let total = 0;
  for (const key of RES_KEYS) {
    total += gains[key];
  }
  return total;
}

function structureValue(st) {
  return VALUE[st.type] * st.level;
}

function population(items) {
  let total = 0;
  for (const st of items) {
    total += CAPACITY[st.type] * st.level;
  }
  return total;
}

function happiness(items, famine) {
  let temples = 0;
  let markets = 0;
  for (const st of items) {
    if (st.type === "temple") {
      temples += st.level;
    } else if (st.type === "marketplace") {
      markets += st.level;
    }
  }
  let base = 50 + temples * 6 + markets * 3 - famine * FAMINE_PENALTY;
  base -= floorDiv(Math.max(0, population(items) - 40), 10);
  return clamp(base, 0, 100);
}

function civScore(items, state) {
  let value = 0;
  let treasury = 0;
  for (const st of items) {
    value += structureValue(st);
  }
  for (const key of RES_KEYS) {
    treasury += state.res[key];
  }
  return value + floorDiv(treasury, 10) + floorDiv(state.happiness, 2);
}

module.exports = {
  MAX_STRUCTURES,
  MAX_LEVEL,
  RES_KEYS,
  STRUCT_TYPES,
  BASE_COST,
  BASE_PROD,
  CAPACITY,
  VALUE,
  ERA_GATE,
  DomainError,
  floorDiv,
  clamp,
  newState,
  newStructure,
  eraName,
  scaledCost,
  production,
  outputTotal,
  structureValue,
  population,
  happiness,
  civScore,
};
