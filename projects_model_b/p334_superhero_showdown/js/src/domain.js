"use strict";

const MAX_HEROES = 64;
const MAX_VILLAINS = 32;
const JOURNAL_CAP = 4096;
const CRIT_COMBO = 5;
const ARMOR_BPS_MAX = 9000;

const POWER_MIN = 1;
const POWER_MAX = 999;
const AGILITY_MIN = 1;
const AGILITY_MAX = 999;
const ENERGY_MIN = 0;
const ENERGY_MAX = 100000;
const COMBO_MIN = 1;
const COMBO_MAX = 20;
const HP_MIN = 1;
const HP_MAX = 100000;
const THREAT_MIN = 1;
const THREAT_MAX = 10;
const TOPK_MIN = 1;
const TOPK_MAX = 64;
const DAMAGE_MIN = 0;
const DAMAGE_MAX = 1000000000;

function createHero(hid, name, power, agility, energy) {
  return {
    hid: hid,
    name: name,
    power: power,
    agility: agility,
    energy: energy,
    energyMax: energy,
    strikes: 0,
    totalDamage: 0,
  };
}

function heroInvariant(hero) {
  return hero.energy >= 0 && hero.energy <= hero.energyMax
    && hero.strikes >= 0 && hero.totalDamage >= 0;
}

function createVillain(vid, hp, armor, threat) {
  return {
    vid: vid,
    hp: hp,
    hpMax: hp,
    armor: armor,
    threat: threat,
    strikes: 0,
    totalDamage: 0,
  };
}

function villainDefeated(villain) {
  return villain.hp === 0;
}

function villainInvariant(villain) {
  return villain.hp >= 0 && villain.hp <= villain.hpMax;
}

function comboCost(combo) {
  return 3 + combo * 2;
}

function rawPower(power, agility, combo) {
  return power * 100 + agility * combo * 7 + combo * combo * 3;
}

function armorReduce(raw, armor) {
  return Math.floor(raw * (10000 - armor) / 10000);
}

function critScale(effective, combo) {
  return combo >= CRIT_COMBO ? Math.floor(effective * 3 / 2) : effective;
}

function strikeDamage(power, agility, combo, armor, hp) {
  const effective = critScale(armorReduce(rawPower(power, agility, combo), armor), combo);
  return effective < hp ? effective : hp;
}

function buildHero(hid, name, power, agility, energy) {
  if (!(power >= POWER_MIN && power <= POWER_MAX)) return null;
  if (!(agility >= AGILITY_MIN && agility <= AGILITY_MAX)) return null;
  if (!(energy >= ENERGY_MIN && energy <= ENERGY_MAX)) return null;
  return createHero(hid, name, power, agility, energy);
}

function buildVillain(vid, hp, armor, threat) {
  if (!(hp >= HP_MIN && hp <= HP_MAX)) return null;
  if (!(armor >= 0 && armor <= ARMOR_BPS_MAX)) return null;
  if (!(threat >= THREAT_MIN && threat <= THREAT_MAX)) return null;
  return createVillain(vid, hp, armor, threat);
}

module.exports = {
  MAX_HEROES: MAX_HEROES,
  MAX_VILLAINS: MAX_VILLAINS,
  JOURNAL_CAP: JOURNAL_CAP,
  CRIT_COMBO: CRIT_COMBO,
  ARMOR_BPS_MAX: ARMOR_BPS_MAX,
  POWER_MIN: POWER_MIN, POWER_MAX: POWER_MAX,
  AGILITY_MIN: AGILITY_MIN, AGILITY_MAX: AGILITY_MAX,
  ENERGY_MIN: ENERGY_MIN, ENERGY_MAX: ENERGY_MAX,
  COMBO_MIN: COMBO_MIN, COMBO_MAX: COMBO_MAX,
  HP_MIN: HP_MIN, HP_MAX: HP_MAX,
  THREAT_MIN: THREAT_MIN, THREAT_MAX: THREAT_MAX,
  TOPK_MIN: TOPK_MIN, TOPK_MAX: TOPK_MAX,
  DAMAGE_MIN: DAMAGE_MIN, DAMAGE_MAX: DAMAGE_MAX,
  createHero: createHero, heroInvariant: heroInvariant,
  createVillain: createVillain, villainDefeated: villainDefeated,
  villainInvariant: villainInvariant,
  comboCost: comboCost, rawPower: rawPower, armorReduce: armorReduce,
  critScale: critScale, strikeDamage: strikeDamage,
  buildHero: buildHero, buildVillain: buildVillain,
};
