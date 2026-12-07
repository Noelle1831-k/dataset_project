"use strict";

const { fail } = require("./parser");
const { activeUnits, unitPower, idiv } = require("./store");

function meanAttack(units) {
  if (units.length === 0) {
    return 0;
  }
  let total = 0;
  for (const unit of units) {
    total += unit.attack;
  }
  return idiv(total, units.length);
}

function lowerMedianDefense(units) {
  if (units.length === 0) {
    return 0;
  }
  const values = units.map((unit) => unit.defense).sort((a, b) => a - b);
  return values[idiv(values.length - 1, 2)];
}

function strongest(units) {
  let bestId = "-";
  let bestPower = 0;
  for (const unit of units) {
    const power = unitPower(unit);
    const tieBreak = bestId === "-" || unit.id < bestId;
    if (power > bestPower || (power === bestPower && tieBreak)) {
      bestId = unit.id;
      bestPower = power;
    }
  }
  return { id: bestId, power: bestPower };
}

function runStats(state, args) {
  if (args.length !== 0) {
    return fail("E_ARGS");
  }
  if (!state.initialized) {
    return fail("E_STATE");
  }
  const units = activeUnits(state);
  const allUnits = Object.values(state.units);
  const troops = units.reduce((sum, unit) => sum + unit.troops, 0);
  const best = strongest(units);
  return "STATS " + state.turn + " " + allUnits.length + " " + units.length + " " +
    troops + " " + state.gold + " " + state.supply + " " + state.morale + " " +
    state.battles + " " + state.wins + " " + state.losses + " " +
    meanAttack(units) + " " + lowerMedianDefense(units) + " " + best.id + " " +
    best.power;
}

module.exports = { meanAttack, lowerMedianDefense, strongest, runStats };
