"use strict";

const MAX_STAT = 10000;
const RESERVE = "RESERVE";
const DEPLOYED = "DEPLOYED";
const DESTROYED = "DESTROYED";
const NO_FRONT = "-";

const KIND_BONUS = {
  INFANTRY: 100,
  ARMOR: 160,
  ARTILLERY: 140,
  RECON: 80,
};

const MOVE_COST = {
  INFANTRY: 5,
  ARMOR: 12,
  ARTILLERY: 9,
  RECON: 4,
};

function buildUnit(uid, kind, strength, supply) {
  const clampedStrength = Math.max(0, Math.min(MAX_STAT, strength));
  const clampedSupply = Math.max(0, Math.min(MAX_STAT, supply));
  return {
    uid: uid,
    kind: kind,
    strength: clampedStrength,
    supply: clampedSupply,
    front: NO_FRONT,
    status: RESERVE,
  };
}

function powerOf(unit) {
  const bonus = KIND_BONUS[unit.kind];
  return Math.floor((unit.strength * 3 + unit.supply * 2 + bonus) / 5);
}

function copyUnit(unit) {
  return {
    uid: unit.uid,
    kind: unit.kind,
    strength: unit.strength,
    supply: unit.supply,
    front: unit.front,
    status: unit.status,
  };
}

function isLive(unit) {
  return unit.status !== DESTROYED;
}

function applyDamage(unit, damage, drain) {
  unit.strength = damage > unit.strength ? 0 : unit.strength - damage;
  unit.supply = drain > unit.supply ? 0 : unit.supply - drain;
  if (unit.strength === 0) {
    unit.status = DESTROYED;
    unit.front = NO_FRONT;
    unit.supply = 0;
  }
  return unit;
}

module.exports = {
  MAX_STAT, RESERVE, DEPLOYED, DESTROYED, NO_FRONT, KIND_BONUS, MOVE_COST,
  buildUnit, powerOf, copyUnit, isLive, applyDamage,
};
