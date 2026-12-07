"use strict";

const HOME = "HOME";
const UNIT_CAP = 48;

const UNIT_COST = { INF: 10, ARC: 15, CAV: 25 };
const UNIT_ATK = { INF: 3, ARC: 4, CAV: 6 };
const UNIT_SUP = { INF: 1, ARC: 1, CAV: 2 };

const ENEMY_TERRITORIES = [
  ["NORTH", 24],
  ["SOUTH", 36],
  ["EAST", 52],
  ["WEST", 68],
  ["CAPITAL", 96],
];

function emptyState() {
  return { inited: false, gold: 0, cap: 0, units: [], terrs: [] };
}

function newState(gold, supplyCap) {
  const terrs = [{ name: HOME, defense: 0, base: 0, owned: true }];
  for (let i = 0; i < ENEMY_TERRITORIES.length; i += 1) {
    const pair = ENEMY_TERRITORIES[i];
    terrs.push({ name: pair[0], defense: pair[1], base: pair[1], owned: false });
  }
  return { inited: true, gold, cap: supplyCap, units: [], terrs };
}

function findUnit(state, unitId) {
  let index = 0;
  while (index < state.units.length) {
    if (state.units[index].id === unitId) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function findTerr(state, name) {
  for (let i = 0; i < state.terrs.length; i += 1) {
    if (state.terrs[i].name === name) {
      return state.terrs[i];
    }
  }
  return null;
}

function supplyUsed(state) {
  let total = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    total += unit.count * UNIT_SUP[unit.type];
  }
  return total;
}

function ownedCount(state) {
  let total = 0;
  for (let i = 0; i < state.terrs.length; i += 1) {
    if (state.terrs[i].owned) {
      total += 1;
    }
  }
  return total;
}

function cloneState(state) {
  const units = [];
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    units.push({ id: unit.id, type: unit.type, count: unit.count, terr: unit.terr });
  }
  const terrs = [];
  for (let i = 0; i < state.terrs.length; i += 1) {
    const terr = state.terrs[i];
    terrs.push({ name: terr.name, defense: terr.defense, base: terr.base, owned: terr.owned });
  }
  return { inited: state.inited, gold: state.gold, cap: state.cap, units, terrs };
}

function removeUnit(state, index) {
  if (index < 0 || index >= state.units.length) {
    return false;
  }
  state.units.splice(index, 1);
  return true;
}

module.exports = {
  HOME,
  UNIT_CAP,
  UNIT_COST,
  UNIT_ATK,
  UNIT_SUP,
  ENEMY_TERRITORIES,
  emptyState,
  newState,
  findUnit,
  findTerr,
  supplyUsed,
  ownedCount,
  cloneState,
  removeUnit,
};
