"use strict";

const store = require("./store");

function filterUnits(state, terrName) {
  const result = [];
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    if (terrName === null || unit.terr === terrName) {
      result.push(unit);
    }
  }
  return result;
}

function countIn(state, terrName) {
  let total = 0;
  const units = filterUnits(state, terrName);
  for (let i = 0; i < units.length; i += 1) {
    total += 1;
  }
  return total;
}

function strongest(state, terrName) {
  let best = null;
  const units = filterUnits(state, terrName);
  for (let i = 0; i < units.length; i += 1) {
    const unit = units[i];
    if (best === null) {
      best = unit;
      continue;
    }
    const power = unit.count * store.UNIT_ATK[unit.type];
    const bestPower = best.count * store.UNIT_ATK[best.type];
    if (power > bestPower) {
      best = unit;
    } else if (power === bestPower && unit.id < best.id) {
      best = unit;
    }
  }
  return best;
}

module.exports = { filterUnits, countIn, strongest };
