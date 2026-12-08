"use strict";

const WEAPON_BONUS = { sword: 6, axe: 9, spear: 4 };
const STATS = ["atk", "def", "spd"];
const ENEMY_NAMES = ["grunt", "brute", "wraith", "sentinel", "reaver"];
const MIN_DAMAGE = 1;
const KILL_BONUS = 50;
const BASE_HP = 40;
const HP_PER_ID = 7;
const HP_PER_LEVEL = 5;
const BASE_DEF = 2;

function weaponBonus(name) {
  if (Object.prototype.hasOwnProperty.call(WEAPON_BONUS, name)) {
    return WEAPON_BONUS[name];
  }
  return null;
}

function isStat(name) {
  return STATS.includes(name);
}

function waveSize(level) {
  return 6 + level * 2;
}

function enemyName(eid) {
  return ENEMY_NAMES[(eid - 1) % ENEMY_NAMES.length];
}

function makeEnemy(eid, level) {
  const hp = BASE_HP + eid * HP_PER_ID + level * HP_PER_LEVEL;
  const defense = BASE_DEF + (eid % 4) + level;
  return {
    id: eid,
    name: enemyName(eid),
    hp,
    max_hp: hp,
    def: defense,
    alive: true,
    damage: 0,
  };
}

function upgradeCost(level) {
  return 40 + level * 20;
}

function resolveDamage(power, weapon, atkLevel, defense) {
  const raw = power + weaponBonus(weapon) + atkLevel * 2 - defense;
  return raw > MIN_DAMAGE ? raw : MIN_DAMAGE;
}

function killBonus(maxHp) {
  return KILL_BONUS + maxHp;
}

function hpPool(level) {
  let total = 0;
  const count = waveSize(level);
  for (let eid = 1; eid <= count; eid += 1) {
    total += BASE_HP + eid * HP_PER_ID + level * HP_PER_LEVEL;
  }
  return total;
}

module.exports = {
  WEAPON_BONUS,
  STATS,
  ENEMY_NAMES,
  MIN_DAMAGE,
  KILL_BONUS,
  weaponBonus,
  isStat,
  waveSize,
  enemyName,
  makeEnemy,
  upgradeCost,
  resolveDamage,
  killBonus,
  hpPool,
};
