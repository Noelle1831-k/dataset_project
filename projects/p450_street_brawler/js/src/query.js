"use strict";

const { aliveEntities, findEntity, threatOf } = require("./store");

function entityLine(entity) {
  const alive = entity.alive ? 1 : 0;
  return "E " + entity.ident + " " + entity.name + " " + entity.hp + " " + entity.atk + " " +
    entity.tier + " " + entity.guard + " " + alive;
}

function matches(entity, mode, arg) {
  if (mode === "all") {
    return true;
  }
  if (mode === "alive") {
    return entity.alive;
  }
  if (mode === "tier") {
    return entity.tier === arg;
  }
  if (mode === "hp") {
    return entity.hp >= arg;
  }
  if (mode === "name") {
    return entity.name.startsWith(arg);
  }
  return false;
}

function compareIds(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function select(world, mode, arg) {
  const chosen = [];
  for (let i = 0; i < world.entities.length; i += 1) {
    const entity = world.entities[i];
    if (!entity.used) {
      continue;
    }
    if (matches(entity, mode, arg)) {
      chosen.push(entity);
    }
  }
  chosen.sort(compareIds);
  return chosen;
}

function runQuery(world, mode, arg) {
  const chosen = select(world, mode, arg);
  const lines = ["Q " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    lines.push(entityLine(chosen[i]));
  }
  return lines;
}

module.exports = { entityLine, matches, compareIds, select, runQuery };
