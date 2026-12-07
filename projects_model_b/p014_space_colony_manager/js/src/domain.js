"use strict";

const BASE_CAPACITY = 10;
const MAX_LEVEL = 5;

const PLANETS = {
  mars: { credits: 1000, alloy: 300, food: 220, research: 0, pop: 10, morale: 5500 },
  europa: { credits: 900, alloy: 240, food: 200, research: 10, pop: 9, morale: 6000 },
  terra: { credits: 850, alloy: 220, food: 260, research: 0, pop: 10, morale: 5000 },
};

const BUILD_SPECS = {
  hab: { credits: 120, alloy: 40 },
  lab: { credits: 180, alloy: 30 },
  extractor: { credits: 150, alloy: 60 },
  solar: { credits: 140, alloy: 20 },
};

class GameError extends Error {
  constructor(code, detail) {
    super(code);
    this.name = "GameError";
    this.code = code;
    this.detail = detail || "";
  }
}

function structureLabel(ident) {
  return "S" + String(ident);
}

function structureOutput(kind, level, planet) {
  if (kind === "hab") {
    return 8 * level;
  }
  if (kind === "lab") {
    return level + 2 + (planet === "europa" ? 1 : 0);
  }
  if (kind === "extractor") {
    return 2 * level + 3 + (planet === "mars" ? 1 : 0);
  }
  return level + 4;
}

function createState(name, planet) {
  const start = PLANETS[planet];
  return {
    name,
    planet,
    credits: start.credits,
    alloy: start.alloy,
    food: start.food,
    research: start.research,
    pop: start.pop,
    morale: start.morale,
    turn: 0,
    built: 0,
    upgraded: 0,
    rollbacks: 0,
    alerts: 0,
    shortages: 0,
    overcrowded: 0,
  };
}

function snapshotState(state) {
  return {
    credits: state.credits,
    alloy: state.alloy,
    food: state.food,
    research: state.research,
    pop: state.pop,
    morale: state.morale,
    turn: state.turn,
    built: state.built,
    upgraded: state.upgraded,
    rollbacks: state.rollbacks,
    alerts: state.alerts,
    shortages: state.shortages,
    overcrowded: state.overcrowded,
  };
}

function restoreState(state, snap) {
  for (const key of Object.keys(snap)) {
    state[key] = snap[key];
  }
}

module.exports = {
  BASE_CAPACITY,
  MAX_LEVEL,
  PLANETS,
  BUILD_SPECS,
  GameError,
  structureLabel,
  structureOutput,
  createState,
  snapshotState,
  restoreState,
};
