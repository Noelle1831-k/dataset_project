"use strict";

const BOARD_MIN = 0;
const BOARD_MAX = 100;
const POWER_MIN = 1;
const POWER_MAX = 1000;
const SUPPLY_MIN = 0;
const SUPPLY_MAX = 1000;
const ACTIVE = "ACTIVE";
const ROUTED = "ROUTED";
const FACTIONS = ["A", "B"];
const STATUSES = [ACTIVE, ROUTED];

function makeUnit(uid, faction, x, y, power, supply) {
  if (!FACTIONS.includes(faction)) {
    throw new Error("faction");
  }
  if (x < BOARD_MIN || x > BOARD_MAX || y < BOARD_MIN || y > BOARD_MAX) {
    throw new Error("board");
  }
  if (power < POWER_MIN || power > POWER_MAX) {
    throw new Error("power");
  }
  if (supply < SUPPLY_MIN || supply > SUPPLY_MAX) {
    throw new Error("supply");
  }
  return { uid, faction, x, y, power, supply, status: ACTIVE };
}

function cloneUnit(unit) {
  return {
    uid: unit.uid,
    faction: unit.faction,
    x: unit.x,
    y: unit.y,
    power: unit.power,
    supply: unit.supply,
    status: unit.status,
  };
}

function canAct(unit) {
  return unit.status === ACTIVE;
}

function statusForPower(power) {
  return power > 0 ? ACTIVE : ROUTED;
}

function unitLine(unit) {
  return `UNIT id=${unit.uid} faction=${unit.faction} x=${unit.x} ` +
    `y=${unit.y} power=${unit.power} supply=${unit.supply} ` +
    `status=${unit.status}`;
}

function unitPayload(unit) {
  return cloneUnit(unit);
}

function unitFromPayload(payload) {
  return cloneUnit(payload);
}

module.exports = {
  BOARD_MIN,
  BOARD_MAX,
  ACTIVE,
  ROUTED,
  FACTIONS,
  STATUSES,
  makeUnit,
  cloneUnit,
  canAct,
  statusForPower,
  unitLine,
  unitPayload,
  unitFromPayload,
};
