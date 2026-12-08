"use strict";

// Arena entities, role bases, gear and integer combat arithmetic.
const ROLE_BASE = {
  STRIKER: { hp: 100, atk: 14, def: 4 },
  GUARDIAN: { hp: 120, atk: 10, def: 7 },
  RAVAGER: { hp: 90, atk: 16, def: 3 },
};
const GEAR_BONUS = {
  BLADE: { hp: 0, atk: 6, def: 0 },
  AEGIS: { hp: 0, atk: 0, def: 4 },
  CORE: { hp: 20, atk: 0, def: 0 },
  AMP: { hp: 0, atk: 2, def: 2 },
};
const ROLE_NAMES = Object.keys(ROLE_BASE);
const GEAR_NAMES = Object.keys(GEAR_BONUS);

function createPlayer(pid, role) {
  if (!Object.prototype.hasOwnProperty.call(ROLE_BASE, role)) {
    return { player: null, error: "UNKNOWN_ROLE" };
  }
  const base = ROLE_BASE[role];
  const player = {
    pid, role, baseHp: base.hp, maxHp: base.hp, hp: base.hp,
    atk: base.atk, def: base.def, item: "-", score: 0,
    wins: 0, losses: 0, kos: 0,
  };
  return { player, error: null };
}

function clonePlayer(player) {
  return Object.assign({}, player);
}

function applyGear(player, item) {
  if (!Object.prototype.hasOwnProperty.call(GEAR_BONUS, item)) {
    return "UNKNOWN_ITEM";
  }
  const bonus = GEAR_BONUS[item];
  const base = ROLE_BASE[player.role];
  player.maxHp = base.hp + bonus.hp;
  player.atk = base.atk + bonus.atk;
  player.def = base.def + bonus.def;
  player.item = item;
  if (player.hp > player.maxHp) {
    player.hp = player.maxHp;
  }
  return null;
}

function isAlive(player) {
  return player.hp > 0;
}

function strikeDamage(attacker, target) {
  let damage = attacker.atk - target.def;
  if (damage < 1) {
    damage = 1;
  }
  if (attacker.role === "STRIKER") {
    damage += 2;
  }
  if (attacker.hp * 2 <= attacker.maxHp) {
    damage += 3;
  }
  return damage;
}

module.exports = { ROLE_BASE, GEAR_BONUS, ROLE_NAMES, GEAR_NAMES,
  createPlayer, clonePlayer, applyGear, isAlive, strikeDamage };
