"use strict";

const ROLE_ORDER = ["vanguard", "ranger", "medic"];
const STATUS_ACTIVE = 1;
const STATUS_RESERVE = 0;

function makeUnit(uid, name, role, power, stamina, cost) {
  if (!ROLE_ORDER.includes(role)) {
    throw new Error("role");
  }
  return {
    id: uid,
    name: name,
    role: role,
    power: power,
    stamina: stamina,
    cost: cost,
    active: STATUS_ACTIVE,
  };
}

function copyUnit(unit) {
  return {
    id: unit.id,
    name: unit.name,
    role: unit.role,
    power: unit.power,
    stamina: unit.stamina,
    cost: unit.cost,
    active: unit.active,
  };
}

function adjustedPower(unit) {
  if (unit.role === "vanguard") {
    return Math.floor(unit.power * 11 / 10);
  }
  if (unit.role === "ranger") {
    return Math.floor(unit.power * 12 / 10);
  }
  return Math.floor(unit.power * 9 / 10);
}

function withStats(unit, power, stamina, cost) {
  const changed = copyUnit(unit);
  if (power !== null) {
    changed.power = power;
  }
  if (stamina !== null) {
    changed.stamina = stamina;
  }
  if (cost !== null) {
    changed.cost = cost;
  }
  return changed;
}

function unitLine(unit) {
  return "UNIT id=" + unit.id + " name=" + unit.name + " role=" + unit.role +
    " power=" + unit.power + " stamina=" + unit.stamina +
    " cost=" + unit.cost + " active=" + unit.active;
}

module.exports = {
  ROLE_ORDER,
  STATUS_ACTIVE,
  STATUS_RESERVE,
  makeUnit,
  copyUnit,
  adjustedPower,
  withStats,
  unitLine,
};
