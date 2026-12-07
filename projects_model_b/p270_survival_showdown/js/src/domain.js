"use strict";
const HP_CAP = 200;
const AMMO_CAP = 300;
const ARMOR_CAP = 100;
const ENEMY_CAP = 120;
const MAX_SECTOR = 9;
const KINDS = ["grunt", "brute", "stalker"];
const WEAPON_KEYS = ["pistol", "rifle", "smg", "shotgun"];
const SUPPLY_KEYS = ["medkit", "ammo", "armor"];
const WEAPONS = {
  pistol: { cost: 1, multiplier: 2, reach: 3 },
  rifle: { cost: 3, multiplier: 4, reach: 5 },
  smg: { cost: 2, multiplier: 3, reach: 2 },
  shotgun: { cost: 4, multiplier: 5, reach: 1 },
};
const SUPPLY_PRICES = { medkit: 12, ammo: 4, armor: 9 };

function buildPlayer(hp, ammo, armor, sector, baseWave) {
  return { hp, ammo, armor, sector, baseWave };
}

function buildEnemy(ident, kind, hp, threat, sector, tick) {
  return { ident, kind, hp, maxHp: hp, threat, sector,
    active: true, spawnedTick: tick };
}

function isAlive(player) {
  return player.hp > 0;
}

function enemyState(enemy) {
  return enemy.active ? "active" : "down";
}

function currentWave(player, kills) {
  return Math.min(20, player.baseWave + Math.floor(kills / 4));
}

function supplyTarget(player, kind) {
  if (kind === "medkit") {
    return { field: "hp", cap: HP_CAP };
  }
  if (kind === "ammo") {
    return { field: "ammo", cap: AMMO_CAP };
  }
  return { field: "armor", cap: ARMOR_CAP };
}

module.exports = {
  HP_CAP, AMMO_CAP, ARMOR_CAP, ENEMY_CAP, MAX_SECTOR, KINDS,
  WEAPON_KEYS, SUPPLY_KEYS, WEAPONS, SUPPLY_PRICES,
  buildPlayer, buildEnemy, isAlive, enemyState, currentWave, supplyTarget,
};
