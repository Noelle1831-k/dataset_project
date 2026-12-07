"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function powerSum(state) {
  let total = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    total += unit.count * store.UNIT_ATK[unit.type];
  }
  return total;
}

function medianPower(state) {
  const powers = [];
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    powers.push(unit.count * store.UNIT_ATK[unit.type]);
  }
  powers.sort((left, right) => left - right);
  const size = powers.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return powers[middle];
  }
  return Math.floor((powers[middle - 1] + powers[middle]) / 2);
}

function stats(state) {
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  const best = query.strongest(state, null);
  const topId = best === null ? "-" : best.id;
  return [
    "UNITS " + state.units.length,
    "GOLD " + state.gold,
    "SUPPLY " + store.supplyUsed(state) + " " + state.cap,
    "TERR " + store.ownedCount(state) + " " + state.terrs.length,
    "POWER " + powerSum(state),
    "TOP " + topId,
    "MEDIAN " + medianPower(state),
  ];
}

module.exports = { powerSum, medianPower, stats };
