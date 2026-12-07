"use strict";

const { addEntity, findEntity } = require("./store");
const history = require("./history");

const ENERGY_CAP = 120;
const SPECIAL_COSTS = { flurry: 20, heavy: 30, sweep: 15 };

function spawn(world, ident, name, hp, atk, tier) {
  if (findEntity(world, ident) !== null) {
    return ["DUPLICATE", null];
  }
  const entity = addEntity(world, ident, name, hp, atk, tier);
  if (entity === null) {
    return ["STATE", null];
  }
  history.record(world, 0, entity.slot);
  return [null, "OK " + ident + " " + hp];
}

function applyDamage(world, entity, damage, comboBonus) {
  entity.hp = entity.hp - damage;
  if (entity.hp < 0) {
    entity.hp = 0;
  }
  world.damage += damage;
  world.hits += 1;
  let flag = 0;
  if (entity.hp === 0 && entity.alive) {
    entity.alive = false;
    world.defeated += 1;
    flag = 1;
    const reward = 50 + 3 * entity.atk + 20 * entity.tier + 10 * world.level + 5 * comboBonus;
    world.score += reward;
  }
  return flag;
}

function strike(world, ident, combo) {
  const entity = findEntity(world, ident);
  if (entity === null || !entity.alive) {
    return ["NOTFOUND", null];
  }
  history.record(world, 1, entity.slot);
  let base = 4 + 3 * combo + 2 * world.level - 2 * entity.tier;
  if (base < 1) {
    base = 1;
  }
  let damage = base;
  if (entity.guard > 0) {
    damage = Math.floor(base / 2);
    entity.guard = entity.guard - 2 * combo;
    if (entity.guard < 0) {
      entity.guard = 0;
    }
  }
  world.energy += 3;
  if (world.energy > ENERGY_CAP) {
    world.energy = ENERGY_CAP;
  }
  const flag = applyDamage(world, entity, damage, combo);
  const line = "HIT " + ident + " " + damage + " " + entity.hp + " " + flag;
  return [null, line];
}

function guard(world, ident, shield) {
  const entity = findEntity(world, ident);
  if (entity === null || !entity.alive) {
    return ["NOTFOUND", null];
  }
  history.record(world, 2, entity.slot);
  entity.guard = shield;
  return [null, "OK " + ident + " " + shield];
}

function special(world, ident, kind) {
  const entity = findEntity(world, ident);
  if (entity === null || !entity.alive) {
    return ["NOTFOUND", null];
  }
  const cost = SPECIAL_COSTS[kind];
  if (world.energy < cost) {
    return ["STATE", null];
  }
  history.record(world, 3, entity.slot);
  world.energy -= cost;
  let damage = 0;
  if (kind === "flurry") {
    damage = 3 * (3 + world.level);
  } else if (kind === "heavy") {
    damage = 20 + 4 * world.level - 2 * entity.tier;
    if (entity.guard > 0) {
      damage = Math.floor(damage / 2);
    }
  } else {
    if (entity.guard > 0) {
      damage = 6 + 2 * world.level + 2 * entity.guard;
      entity.guard = 0;
    } else {
      damage = 6 + 2 * world.level;
    }
  }
  const flag = applyDamage(world, entity, damage, 0);
  const line = "SP " + kind + " " + ident + " " + damage + " " + entity.hp + " " + world.energy + " " + flag;
  return [null, line];
}

module.exports = { ENERGY_CAP, SPECIAL_COSTS, spawn, applyDamage, strike, guard, special };
