"use strict";

const SECTOR_COUNT = 5;
const MAX_HISTORY = 200;
const MAX_GOLD = 1000000;
const MAX_SUPPLY = 1000000;
const MAX_ENEMY = 999;
const INITIAL_ENEMY = [40, 60, 80, 100, 120];

function createWorld() {
  return {
    initialized: false,
    gold: 0,
    supply: 0,
    turn: 0,
    turnLimit: 1,
    reserve: 0,
    history: [],
    sectors: [],
  };
}

function resetWorld(world, gold, supply, turnLimit) {
  world.initialized = true;
  world.gold = gold;
  world.supply = supply;
  world.turn = 0;
  world.turnLimit = turnLimit;
  world.reserve = 0;
  world.history = [];
  world.sectors = [];
  for (let idx = 0; idx < SECTOR_COUNT; idx += 1) {
    world.sectors.push({ id: idx + 1, enemy: INITIAL_ENEMY[idx], own: 0 });
  }
}

function sectorAt(world, sid) {
  if (sid < 1 || sid > SECTOR_COUNT) {
    return null;
  }
  return world.sectors[sid - 1];
}

function totalOwn(world) {
  let total = 0;
  for (const sec of world.sectors) {
    total += sec.own;
  }
  return total;
}

function totalEnemy(world) {
  let total = 0;
  for (const sec of world.sectors) {
    total += sec.enemy;
  }
  return total;
}

function controlledCount(world) {
  let count = 0;
  for (const sec of world.sectors) {
    if (sec.own > 0 && sec.enemy === 0) {
      count += 1;
    }
  }
  return count;
}

function statusOf(sec) {
  if (sec.own > 0 && sec.enemy === 0) {
    return "HELD";
  }
  if (sec.own > 0) {
    return "CONTESTED";
  }
  if (sec.enemy > 0) {
    return "ENEMY";
  }
  return "EMPTY";
}

function powerOf(sec) {
  return sec.own * 2 - sec.enemy;
}

function threatOf(sec) {
  return sec.enemy - sec.own * 2;
}

module.exports = {
  SECTOR_COUNT, MAX_HISTORY, MAX_GOLD, MAX_SUPPLY, MAX_ENEMY, INITIAL_ENEMY,
  createWorld, resetWorld, sectorAt, totalOwn, totalEnemy, controlledCount,
  statusOf, powerOf, threatOf,
};
