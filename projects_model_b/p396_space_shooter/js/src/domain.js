"use strict";

const ACTIVE = "active";
const DESTROYED = "destroyed";
const MAX_STAT = 100;
const ENEMY_TYPES = {
  scout: { base: 100, rank: 1 },
  fighter: { base: 250, rank: 2 },
  boss: { base: 1000, rank: 3 },
};

function buildShip(power, hull, shield) {
  return {
    x: 500, y: 500, power, hull, shield,
    fuel: 100, credits: 0, score: 0, kills: 0,
  };
}

function buildEnemy(ident, kind, x, y, hp) {
  return { ident, kind, x, y, hp, maxHp: hp, status: ACTIVE };
}

function validKind(kind) {
  return Object.hasOwn(ENEMY_TYPES, kind);
}

function validStatus(status) {
  return status === ACTIVE || status === DESTROYED;
}

function killReward(enemy) {
  const base = ENEMY_TYPES[enemy.kind].base;
  return { points: base + enemy.maxHp * 2, credits: Math.floor(base / 10) };
}

module.exports = {
  ACTIVE, DESTROYED, MAX_STAT, ENEMY_TYPES,
  buildShip, buildEnemy, validKind, validStatus, killReward,
};
