"use strict";

const parser = require("./parser");
const store = require("./store");

function deploy(world, tokens) {
  if (tokens.length !== 6) {
    return "ERR ARGS";
  }
  const unitId = parser.parsePositive(tokens[1]);
  if (unitId === null || unitId > 1000000) {
    return "ERR ID";
  }
  if (!parser.validName(tokens[2])) {
    return "ERR NAME";
  }
  const power = parser.parsePositive(tokens[3]);
  if (power === null || power > 1000) {
    return "ERR POWER";
  }
  const sector = parser.parsePositive(tokens[4]);
  if (sector === null || sector > world.sectors) {
    return "ERR SECTOR";
  }
  const cost = parser.parseNonNegative(tokens[5]);
  if (cost === null) {
    return "ERR COST";
  }
  if (store.findUnit(world, unitId) !== null) {
    return "ERR DUP";
  }
  if (cost > world.supplyLeft) {
    return "ERR SUPPLY";
  }
  if (world.units.length >= store.MAX_UNITS) {
    return "ERR CAPACITY";
  }
  const unit = store.addUnit(world, unitId, tokens[2], power, sector, cost);
  return "OK DEPLOY " + unit.id + " " + unit.name;
}

function move(world, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARGS";
  }
  const unitId = parser.parsePositive(tokens[1]);
  if (unitId === null) {
    return "ERR ID";
  }
  const unit = store.findUnit(world, unitId);
  if (unit === null) {
    return "ERR ID";
  }
  if (unit.status !== store.ACTIVE) {
    return "ERR STATUS";
  }
  const sector = parser.parsePositive(tokens[2]);
  if (sector === null || sector > world.sectors) {
    return "ERR SECTOR";
  }
  if (sector === unit.sector) {
    return "ERR SAME";
  }
  unit.sector = sector;
  return "OK MOVE " + unit.id + " " + sector;
}

function resolveCombat(attacker, target) {
  const diff = attacker.power - target.power;
  if (diff > 2) {
    const cut = Math.floor(target.power / 5);
    target.status = store.DEFEATED;
    attacker.power = Math.max(1, attacker.power - cut);
    return "WIN";
  } else if (diff >= -2) {
    attacker.power = Math.max(1, attacker.power - 5);
    target.power = Math.max(1, target.power - 5);
    return "DRAW";
  } else {
    attacker.power = Math.max(1, attacker.power - 15);
    return "LOSE";
  }
}

function act(world, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARGS";
  }
  const attackerId = parser.parsePositive(tokens[1]);
  const targetId = parser.parsePositive(tokens[2]);
  if (attackerId === null || targetId === null) {
    return "ERR ID";
  }
  const attacker = store.findUnit(world, attackerId);
  const target = store.findUnit(world, targetId);
  if (attacker === null || target === null) {
    return "ERR ID";
  }
  if (attackerId === targetId) {
    return "ERR TARGET";
  }
  if (attacker.status !== store.ACTIVE || target.status !== store.ACTIVE) {
    return "ERR STATUS";
  }
  if (attacker.sector !== target.sector) {
    return "ERR RANGE";
  }
  const result = resolveCombat(attacker, target);
  return "OK ACT " + attackerId + " " + targetId + " " + result;
}

module.exports = { deploy, move, act, resolveCombat };
