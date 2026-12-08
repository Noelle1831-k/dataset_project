"use strict";

const WEAPONS = { pistol: [10, 1], rifle: [25, 3], cannon: [60, 5] };
const ABILITIES = ["damage", "armor", "magazine"];
const SLOTS = { damage: "damageLevel", armor: "armorLevel", magazine: "magLevel" };
const DIRS = { north: [0, 1], south: [0, -1], east: [1, 0], west: [-1, 0] };

function createState(overrides = {}) {
  // Build a fresh run state with stable integer defaults.
  return Object.assign({
    initialized: false, level: 0, hp: 0, maxHp: 0, ammo: 0, score: 0,
    x: 0, y: 0, turn: 0, kills: 0, moves: 0, upgrades: 0,
    damageDealt: 0, damageLevel: 0, armorLevel: 0, magLevel: 0,
  }, overrides);
}

function createEnemy(eid, kind, x, y, maxHp, bounty) {
  // One arena opponent with full hit points and an alive status.
  return { eid, kind, x, y, hp: maxHp, maxHp, bounty, status: "alive" };
}

function spawnEnemies(level) {
  // Derive the level roster deterministically from level and index.
  const count = 3 + (level >= 5 ? 1 : 0) + (level >= 10 ? 1 : 0);
  const roster = [];
  for (let index = 1; index <= count; index += 1) {
    let kind = "grunt";
    if (index === count && level % 5 === 0) kind = "boss";
    else if ((index + level) % 3 === 0) kind = "elite";
    let maxHp = 30 + level * 4;
    let bounty = 20 + level;
    if (kind === "elite") {
      maxHp = 55 + level * 6;
      bounty = 45 + level * 2;
    } else if (kind === "boss") {
      maxHp = 180 + level * 15;
      bounty = 120 + level * 5;
    }
    roster.push(createEnemy(index, kind, (level * 2 + index * 3) % 8, (level + index * 5) % 8, maxHp, bounty));
  }
  return roster;
}

function clamp(value, low, high) {
  // Bound an integer without relying on floating point.
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function upgradeLevel(state, ability) {
  return state[SLOTS[ability]];
}

function upgradeCost(ability, level) {
  const bases = { damage: 50, armor: 40, magazine: 30 };
  const steps = { damage: 40, armor: 30, magazine: 20 };
  return bases[ability] + steps[ability] * level;
}

function applyUpgrade(state, ability) {
  // Raise one capped track; magazine upgrades also grant ten rounds.
  const current = upgradeLevel(state, ability);
  if (current >= 5) return null;
  state[SLOTS[ability]] = current + 1;
  if (ability === "magazine") state.ammo += 10;
  return current + 1;
}

module.exports = { WEAPONS, ABILITIES, DIRS, createState, spawnEnemies, clamp, upgradeLevel, upgradeCost, applyUpgrade };
