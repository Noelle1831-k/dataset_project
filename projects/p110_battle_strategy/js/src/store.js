"use strict";

const MAX_UNITS = 128;
const MAX_SECTORS = 64;
const ACTIVE = 0;
const DEFEATED = 1;
const STATUS_NAMES = ["ACTIVE", "DEFEATED"];

function newWorld() {
  return {
    ready: false,
    sectors: 0,
    supplyTotal: 0,
    supplyLeft: 0,
    units: [],
  };
}

function resetWorld(world, sectors, supply) {
  world.ready = true;
  world.sectors = sectors;
  world.supplyTotal = supply;
  world.supplyLeft = supply;
  world.units = [];
}

function findUnit(world, unitId) {
  for (let i = 0; i < world.units.length; i += 1) {
    if (world.units[i].id === unitId) {
      return world.units[i];
    }
  }
  return null;
}

function addUnit(world, unitId, name, power, sector, cost) {
  if (world.units.length >= MAX_UNITS) {
    return null;
  }
  const unit = { id: unitId, name, power, sector, cost, status: ACTIVE };
  world.units.push(unit);
  world.supplyLeft -= cost;
  return unit;
}

function countStatus(world, status) {
  let total = 0;
  for (const unit of world.units) {
    if (unit.status === status) {
      total += 1;
    }
  }
  return total;
}

function distinctSectors(world) {
  const seen = [];
  for (const unit of world.units) {
    if (seen.indexOf(unit.sector) < 0) {
      seen.push(unit.sector);
    }
  }
  return seen.length;
}

module.exports = {
  MAX_UNITS, MAX_SECTORS, ACTIVE, DEFEATED, STATUS_NAMES,
  newWorld, resetWorld, findUnit, addUnit, countStatus, distinctSectors,
};
