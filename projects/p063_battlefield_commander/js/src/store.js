"use strict";

const TERRAIN = ["PLAIN", "FOREST", "HILL", "PLAIN", "RIVER",
  "HILL", "FOREST", "PLAIN", "RIDGE"];
const FACTORS = {
  PLAIN: { INF: 100, CAV: 120, ARC: 90 },
  FOREST: { INF: 110, CAV: 70, ARC: 80 },
  HILL: { INF: 90, CAV: 80, ARC: 120 },
  RIVER: { INF: 80, CAV: 60, ARC: 100 },
  RIDGE: { INF: 100, CAV: 70, ARC: 110 }
};
const MAX_HISTORY = 128;

function idiv(numerator, denominator) {
  return Math.floor(numerator / denominator);
}

function newState() {
  return {
    initialized: false, gold: 0, supply: 0, morale: 0,
    turn: 0, battles: 0, wins: 0, losses: 0,
    units: {}, history: []
  };
}

function terrainOf(sector) {
  return TERRAIN[sector];
}

function terrainFactor(sector, kind) {
  return FACTORS[TERRAIN[sector]][kind];
}

function findUnit(state, unitId) {
  return state.units[unitId];
}

function activeUnits(state) {
  return Object.values(state.units).filter((unit) => unit.troops > 0 && unit.active);
}

function sectorUnits(state, sector) {
  return activeUnits(state).filter((unit) => unit.sector === sector);
}

function unitPower(unit) {
  const base = unit.troops * (unit.attack * 2 + unit.defense);
  return idiv(base * terrainFactor(unit.sector, unit.kind), 1000);
}

function armyPower(state, sector) {
  let total = 0;
  for (const unit of sectorUnits(state, sector)) {
    total += unitPower(unit);
  }
  return idiv(total * (50 + state.morale), 100);
}

module.exports = {
  TERRAIN, FACTORS, MAX_HISTORY, idiv, newState, terrainOf,
  terrainFactor, findUnit, activeUnits, sectorUnits, unitPower, armyPower
};
