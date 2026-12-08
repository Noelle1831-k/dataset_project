"use strict";
// Domain constants and unit factories shared by every command module.

const INFANTRY = "infantry";
const CAVALRY = "cavalry";
const ARTILLERY = "artillery";
const TYPES = [INFANTRY, CAVALRY, ARTILLERY];
const GARRISON = "garrison";
const MARCHING = "marching";
const FORTIFIED = "fortified";
const ENGAGED = "engaged";
const STATUSES = [GARRISON, MARCHING, FORTIFIED, ENGAGED];
const HOME_BONUS = 500;
const FORTIFY_BONUS = 2000;

function createWorld() {
  return { initialized: false, supply: 0, capacity: 0, tick: 0 };
}

function createUnit(uid, kind, power, upkeep, sector) {
  return { uid, kind, power, upkeep, sector, status: GARRISON, copy() {
    return createCopy(this);
  } };
}

function createCopy(unit) {
  return {
    uid: unit.uid,
    kind: unit.kind,
    power: unit.power,
    upkeep: unit.upkeep,
    sector: unit.sector,
    status: unit.status,
    copy() { return createCopy(this); },
  };
}

function typeValid(kind) {
  return TYPES.includes(kind);
}

function statusValid(status) {
  return STATUSES.includes(status);
}

function battleScore(unit, attacking) {
  let score = unit.power * 10000;
  if (!attacking) {
    score += HOME_BONUS;
    if (unit.status === FORTIFIED) {
      score += FORTIFY_BONUS;
    }
  }
  return score;
}

function afterBattle(winner, loser) {
  winner.power = Math.max(1, winner.power - Math.floor(loser.power / 2));
  winner.status = ENGAGED;
}

function renderUnit(unit) {
  return `UNIT id=${unit.uid} type=${unit.kind} power=${unit.power} ` +
    `upkeep=${unit.upkeep} sector=${unit.sector} status=${unit.status}`;
}

module.exports = {
  INFANTRY, CAVALRY, ARTILLERY, TYPES, GARRISON, MARCHING, FORTIFIED,
  ENGAGED, STATUSES, createWorld, createUnit, typeValid, statusValid,
  battleScore, afterBattle, renderUnit,
};
