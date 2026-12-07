"use strict";

const { bounded, parseRole, parseWeapon, weaponStats } = require("./parser");
const { Fighter } = require("./store");

const ERR_NO_INIT = "ERR NO_INIT";
const ERR_ARGS = "ERR ARGS";
const ERR_DOMAIN = "ERR DOMAIN";
const ERR_DUP_ID = "ERR DUP_ID";
const ERR_CAPACITY = "ERR CAPACITY";
const ERR_NOT_FOUND = "ERR NOT_FOUND";
const ERR_ROLE = "ERR ROLE";
const ERR_AMMO = "ERR AMMO";
const ERR_TARGET = "ERR TARGET";

function add(game, hist, args) {
  if (!game.active) {
    return ERR_NO_INIT;
  }
  if (args.length !== 5) {
    return ERR_ARGS;
  }
  const ident = bounded(args[0], 1, 9999);
  const role = parseRole(args[1]);
  const hp = bounded(args[2], 1, 500);
  const ammo = bounded(args[3], 0, 50);
  const power = bounded(args[4], 0, 100);
  if (ident === null || hp === null || ammo === null || power === null) {
    return ERR_ARGS;
  }
  if (role === null) {
    return ERR_DOMAIN;
  }
  if (game.find(ident) !== null) {
    return ERR_DUP_ID;
  }
  if (game.count() >= game.capacity) {
    return ERR_CAPACITY;
  }
  hist.push(game, "ADD");
  game.insert(new Fighter(ident, role, hp, ammo, power));
  return "OK ADD " + String(ident);
}

function train(game, hist, args) {
  if (!game.active) {
    return ERR_NO_INIT;
  }
  if (args.length !== 3) {
    return ERR_ARGS;
  }
  const ident = bounded(args[0], 1, 9999);
  const powerDelta = bounded(args[1], -100, 100);
  const ammoDelta = bounded(args[2], -100, 100);
  if (ident === null || powerDelta === null || ammoDelta === null) {
    return ERR_ARGS;
  }
  const fighter = game.find(ident);
  if (fighter === null) {
    return ERR_NOT_FOUND;
  }
  hist.push(game, "TRAIN");
  fighter.power = Math.min(100, Math.max(0, fighter.power + powerDelta));
  fighter.ammo = Math.min(50, Math.max(0, fighter.ammo + ammoDelta));
  return "OK TRAIN " + String(ident) + " " + String(fighter.power) + " " + String(fighter.ammo);
}

function shoot(game, hist, args) {
  if (!game.active) {
    return ERR_NO_INIT;
  }
  if (args.length !== 4) {
    return ERR_ARGS;
  }
  const attackerId = bounded(args[0], 1, 9999);
  const targetId = bounded(args[1], 1, 9999);
  const weapon = parseWeapon(args[2]);
  const distance = bounded(args[3], 1, 40);
  if (attackerId === null || targetId === null) {
    return ERR_ARGS;
  }
  if (weapon === null || distance === null) {
    return ERR_DOMAIN;
  }
  if (attackerId === targetId) {
    return ERR_TARGET;
  }
  const attacker = game.find(attackerId);
  const target = game.find(targetId);
  if (attacker === null || target === null) {
    return ERR_NOT_FOUND;
  }
  if (attacker.role === "CIVILIAN") {
    return ERR_ROLE;
  }
  const spec = weaponStats(weapon);
  const cost = spec[0];
  if (attacker.ammo < cost) {
    return ERR_AMMO;
  }
  hist.push(game, "SHOOT");
  const oldAmmo = attacker.ammo;
  const oldPower = attacker.power;
  attacker.ammo -= cost;
  const attack = oldPower * 4 + oldAmmo * 3 + spec[2];
  const defense = target.power * 2 + distance * 9 + Math.floor(target.hp / 12);
  const inRange = distance >= spec[3] && distance <= spec[4];
  const isHit = inRange && attack >= defense;
  game.shots += 1;
  if (!isHit) {
    game.misses += 1;
    return "SHOT " + String(attackerId) + " " + String(targetId) + " " + weapon + " MISS 0 " + String(target.hp) + " " + String(attacker.score);
  }
  game.hits += 1;
  const modeBonus = game.mode === "DUEL" ? 3 : 0;
  let damage = spec[1] + Math.floor(oldPower / 2) + Math.floor(oldAmmo / 4) - Math.floor(distance / 2) - Math.floor(target.power / 6) + modeBonus;
  damage = Math.max(1, damage);
  target.hp -= damage;
  const killed = target.hp <= 0;
  target.hp = Math.max(0, target.hp);
  if (killed) {
    game.kills += 1;
    game.remove(targetId);
  }
  if (target.role === "CIVILIAN") {
    game.civilianHits += 1;
    attacker.score -= game.mode === "DUEL" ? 20 : 30;
  } else if (attacker.role === "COWBOY" && target.role === "OUTLAW") {
    attacker.score += killed ? 25 : 5;
  } else if (attacker.role === "OUTLAW" && target.role === "COWBOY") {
    attacker.score += killed ? 20 : 4;
  } else if (attacker.role === "COWBOY" && target.role === "COWBOY" && killed) {
    attacker.score -= 10;
  } else if (attacker.role === "OUTLAW" && target.role === "OUTLAW" && killed) {
    attacker.score -= 5;
  }
  return "SHOT " + String(attackerId) + " " + String(targetId) + " " + weapon + " HIT " + String(damage) + " " + String(target.hp) + " " + String(attacker.score);
}

module.exports = {
  add,
  train,
  shoot,
  ERR_NO_INIT,
  ERR_ARGS,
  ERR_DOMAIN,
  ERR_DUP_ID,
  ERR_CAPACITY,
  ERR_NOT_FOUND,
  ERR_ROLE,
  ERR_AMMO,
  ERR_TARGET,
};
