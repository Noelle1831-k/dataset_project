"use strict";

const { parseRanged } = require("./parser");

function makeUnit(uid, team, hp, atk) {
  return { uid: uid, team: team, hp: hp, maxHp: hp, atk: atk, kills: 0, alive: true };
}

function copyUnit(unit) {
  return {
    uid: unit.uid, team: unit.team, hp: unit.hp, maxHp: unit.maxHp,
    atk: unit.atk, kills: unit.kills, alive: unit.alive,
  };
}

function isAlive(unit) {
  return unit.alive && unit.hp > 0;
}

function makeArena() {
  return { capacity: 0, order: [], index: new Map(), damageTotal: 0, initialized: false };
}

function resetArena(arena, capacity) {
  arena.capacity = capacity;
  arena.order = [];
  arena.index = new Map();
  arena.damageTotal = 0;
  arena.initialized = true;
}

function findUnit(arena, uid) {
  if (arena.index.has(uid)) {
    return arena.index.get(uid);
  }
  return null;
}

function isFull(arena) {
  return arena.order.length >= arena.capacity;
}

function insertUnit(arena, unit) {
  if (findUnit(arena, unit.uid) !== null) {
    return false;
  }
  if (isFull(arena)) {
    return false;
  }
  arena.index.set(unit.uid, unit);
  arena.order.push(unit);
  return true;
}

function arenaSnapshot(arena) {
  return {
    units: arena.order.map(copyUnit),
    damageTotal: arena.damageTotal,
    capacity: arena.capacity,
  };
}

function restoreArena(arena, snapshot) {
  arena.capacity = snapshot.capacity;
  arena.damageTotal = snapshot.damageTotal;
  arena.order = snapshot.units.map(copyUnit);
  arena.index = new Map();
  for (let i = 0; i < arena.order.length; i += 1) {
    const unit = arena.order[i];
    arena.index.set(unit.uid, unit);
  }
}

function cmdInit(arena, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const parsed = parseRanged(tokens[1], 1, 500);
  if (!parsed.ok) {
    return ["ERR ARG"];
  }
  resetArena(arena, parsed.value);
  history.clear();
  return ["OK INIT " + String(parsed.value)];
}

module.exports = {
  makeUnit, copyUnit, isAlive, makeArena, resetArena,
  findUnit, isFull, insertUnit, arenaSnapshot, restoreArena, cmdInit,
};
