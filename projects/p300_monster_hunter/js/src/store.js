"use strict";

const MAX_CAPACITY = 128;
const MAX_UNDO = 128;
const MAX_ID = 1000000;
const STATUS_ACTIVE = 0;
const STATUS_HUNTED = 1;
const STATUS_ESCAPED = 2;

function createWorld() {
  return {
    inited: false,
    capacity: 0,
    roster: [],
    totalReward: 0,
    totalDamage: 0,
    tracks: 0,
    hunted: 0,
    escaped: 0,
    undos: 0,
    history: [],
  };
}

function resetWorld(world, capacity) {
  world.inited = true;
  world.capacity = capacity;
  world.roster = [];
  world.totalReward = 0;
  world.totalDamage = 0;
  world.tracks = 0;
  world.hunted = 0;
  world.escaped = 0;
  world.undos = 0;
  world.history = [];
  return world;
}

function findMonster(world, monsterId) {
  for (const mon of world.roster) {
    if (mon.id === monsterId) {
      return mon;
    }
  }
  return null;
}

function removeMonster(world, monsterId) {
  for (let i = 0; i < world.roster.length; i += 1) {
    if (world.roster[i].id === monsterId) {
      world.roster.splice(i, 1);
      return true;
    }
  }
  return false;
}

function cloneRoster(world) {
  return world.roster.map((mon) => Object.assign({}, mon));
}

function activeCount(world) {
  let count = 0;
  for (const mon of world.roster) {
    if (mon.status === STATUS_ACTIVE) {
      count += 1;
    }
  }
  return count;
}

function activeHpTotal(world) {
  let total = 0;
  for (const mon of world.roster) {
    if (mon.status === STATUS_ACTIVE) {
      total += mon.hp;
    }
  }
  return total;
}

function maxActiveThreat(world) {
  let best = 0;
  for (const mon of world.roster) {
    if (mon.status === STATUS_ACTIVE && mon.threat > best) {
      best = mon.threat;
    }
  }
  return best;
}

module.exports = {
  MAX_CAPACITY,
  MAX_UNDO,
  MAX_ID,
  STATUS_ACTIVE,
  STATUS_HUNTED,
  STATUS_ESCAPED,
  createWorld,
  resetWorld,
  findMonster,
  removeMonster,
  cloneRoster,
  activeCount,
  activeHpTotal,
  maxActiveThreat,
};
