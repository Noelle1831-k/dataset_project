"use strict";

const AMMO_MAX = 30;
const MAX_TIER = 5;
const START_HP = 100;
const START_AMMO = 30;
const START_TIER = 1;

function newSoldier(sid) {
  return { id: sid, hp: START_HP, ammo: START_AMMO, tier: START_TIER,
    score: 0, shots: 0, kills: 0 };
}

function newEnemy(eid, hp, threat, armor) {
  return { id: eid, hp: hp, maxhp: hp, threat: threat, armor: armor, alive: true };
}

function makeWorld(n, funds) {
  const soldiers = [];
  for (let i = 0; i < n; i += 1) {
    soldiers.push(newSoldier(i + 1));
  }
  return { inited: true, funds: funds, soldiers: soldiers, enemies: [] };
}

function emptyWorld() {
  return { inited: false, funds: 0, soldiers: [], enemies: [] };
}

function findSoldier(world, sid) {
  for (let i = 0; i < world.soldiers.length; i += 1) {
    if (world.soldiers[i].id === sid) {
      return world.soldiers[i];
    }
  }
  return null;
}

function findEnemy(world, eid) {
  for (let i = 0; i < world.enemies.length; i += 1) {
    if (world.enemies[i].id === eid) {
      return world.enemies[i];
    }
  }
  return null;
}

function cloneList(list) {
  const copy = [];
  for (let i = 0; i < list.length; i += 1) {
    copy.push(Object.assign({}, list[i]));
  }
  return copy;
}

function snapshot(world) {
  return { funds: world.funds, soldiers: cloneList(world.soldiers),
    enemies: cloneList(world.enemies) };
}

function restore(world, snap) {
  world.funds = snap.funds;
  world.soldiers = cloneList(snap.soldiers);
  world.enemies = cloneList(snap.enemies);
}

function livingEnemies(world) {
  const result = [];
  for (let i = 0; i < world.enemies.length; i += 1) {
    if (world.enemies[i].alive) {
      result.push(world.enemies[i]);
    }
  }
  return result;
}

function squadKills(world) {
  let total = 0;
  for (let i = 0; i < world.soldiers.length; i += 1) {
    total += world.soldiers[i].kills;
  }
  return total;
}

function squadScore(world) {
  let total = 0;
  for (let i = 0; i < world.soldiers.length; i += 1) {
    total += world.soldiers[i].score;
  }
  return total;
}

module.exports = { AMMO_MAX, MAX_TIER, newSoldier, newEnemy, makeWorld,
  emptyWorld, findSoldier, findEnemy, snapshot, restore, livingEnemies,
  squadKills, squadScore };
