"use strict";

const MAX_ENTITIES = 48;

function makeEntity(slot, ident, name, hp, atk, tier) {
  return {
    slot,
    ident,
    name,
    maxHp: hp,
    hp,
    atk,
    tier,
    guard: 0,
    used: true,
    alive: true,
  };
}

function newWorld() {
  return {
    initialized: false,
    level: 0,
    maxHp: 0,
    energy: 0,
    score: 0,
    damage: 0,
    hits: 0,
    defeated: 0,
    entities: [],
    journal: [],
  };
}

function resetWorld(world, level, maxHp, energy) {
  world.initialized = true;
  world.level = level;
  world.maxHp = maxHp;
  world.energy = energy;
  world.score = 0;
  world.damage = 0;
  world.hits = 0;
  world.defeated = 0;
  world.entities = [];
  world.journal = [];
}

function findEntity(world, ident) {
  for (let i = 0; i < world.entities.length; i += 1) {
    const entity = world.entities[i];
    if (entity.used && entity.ident === ident) {
      return entity;
    }
  }
  return null;
}

function freeSlot(world) {
  for (let slot = 0; slot < MAX_ENTITIES; slot += 1) {
    if (slot >= world.entities.length) {
      return slot;
    }
    if (!world.entities[slot].used) {
      return slot;
    }
  }
  return -1;
}

function addEntity(world, ident, name, hp, atk, tier) {
  const slot = freeSlot(world);
  if (slot < 0) {
    return null;
  }
  const entity = makeEntity(slot, ident, name, hp, atk, tier);
  if (slot === world.entities.length) {
    world.entities.push(entity);
  } else {
    world.entities[slot] = entity;
  }
  return entity;
}

function aliveEntities(world) {
  const result = [];
  for (let i = 0; i < world.entities.length; i += 1) {
    const entity = world.entities[i];
    if (entity.used && entity.alive) {
      result.push(entity);
    }
  }
  return result;
}

function threatOf(entity) {
  return entity.hp + 3 * entity.atk + 15 * entity.tier + 2 * entity.guard;
}

module.exports = {
  MAX_ENTITIES,
  makeEntity,
  newWorld,
  resetWorld,
  findEntity,
  freeSlot,
  addEntity,
  aliveEntities,
  threatOf,
};
