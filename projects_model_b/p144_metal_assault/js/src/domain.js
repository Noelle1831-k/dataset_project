"use strict";

const ACTIVE = "ACTIVE";
const KIA = "KIA";
const ROLE_BONUS = { ASSAULT: 25, RECON: 20, SUPPORT: 30 };

function createUnit(eid, role, hp, atk) {
  if (!Object.prototype.hasOwnProperty.call(ROLE_BONUS, role)) {
    return null;
  }
  if (hp < 1 || hp > 1000 || atk < 1 || atk > 500) {
    return null;
  }
  return { eid, role, hp, atk, kills: 0, status: ACTIVE };
}

function unitScore(unit) {
  return unit.hp * 2 + unit.atk * 3 + ROLE_BONUS[unit.role] + unit.kills * 10;
}

function applyDamage(unit, damage) {
  unit.hp = Math.max(0, unit.hp - damage);
  if (unit.hp === 0) {
    unit.status = KIA;
  }
  return unit;
}

function isAlive(unit) {
  return unit !== undefined && unit !== null && unit.status === ACTIVE;
}

function snapshotUnit(unit) {
  return [unit.eid, unit.role, unit.hp, unit.atk, unit.kills, unit.status];
}

function restoreUnit(row) {
  return {
    eid: row[0], role: row[1], hp: row[2],
    atk: row[3], kills: row[4], status: row[5]
  };
}

module.exports = { ACTIVE, KIA, ROLE_BONUS, createUnit, unitScore,
  applyDamage, isAlive, snapshotUnit, restoreUnit };
