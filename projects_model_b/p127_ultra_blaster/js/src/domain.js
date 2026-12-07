/* Domain constants, entity builders and invariant helpers. */
"use strict";

const WEAPON_FACTORS = Object.freeze({ mk1: 10, mk2: 13, mk3: 16 });
const HULL_CAP = 200;
const SHIELD_CAP = 300;
const ENERGY_CAP = 300;

function validIdentifier(text) {
  return typeof text === "string" && /^[A-Za-z][A-Za-z0-9_]{0,11}$/.test(text);
}

function buildWorld(callsign, weapon, hull, shield, energy, credits) {
  return {
    callsign,
    weapon,
    hull,
    shield,
    energy,
    credits,
    tick: 0,
    score: 0,
    gameover: false,
  };
}

function buildEnemy(identifier, hull, threat, bounty) {
  return { id: identifier, hull, max_hull: hull, threat, bounty };
}

function enemyState(enemy) {
  return enemy.hull > 0 ? "alive" : "destroyed";
}

function absorbDamage(shield, hull, damage) {
  if (damage <= shield) {
    return { shield: shield - damage, hull };
  }
  return { shield: 0, hull: Math.max(0, hull - (damage - shield)) };
}

function cloneEnemies(enemies) {
  return enemies.map((enemy) => ({ ...enemy }));
}

module.exports = {
  WEAPON_FACTORS,
  HULL_CAP,
  SHIELD_CAP,
  ENERGY_CAP,
  validIdentifier,
  buildWorld,
  buildEnemy,
  enemyState,
  absorbDamage,
  cloneEnemies,
};
