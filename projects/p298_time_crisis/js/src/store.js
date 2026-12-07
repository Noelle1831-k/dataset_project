"use strict";

const TYPES = ["GRUNT", "HEAVY", "SNIPER", "BOSS"];
const WEAPONS = ["PISTOL", "RIFLE", "SHOTGUN"];

const MAX_ENEMIES = 64;
const MAX_HISTORY = 64;
const MAX_TICKS = 50;
const MAX_HP = 1000;
const MAX_AMMO = 999;
const MAX_ARMOR = 500;

const WEAPON_STATS = {
  PISTOL: { power: 20, cost: 1, reward: 60 },
  RIFLE: { power: 35, cost: 2, reward: 90 },
  SHOTGUN: { power: 60, cost: 3, reward: 140 },
};

const TYPE_STATS = {
  GRUNT: { weak: 5, reward: 100 },
  HEAVY: { weak: 0, reward: 250 },
  SNIPER: { weak: 8, reward: 300 },
  BOSS: { weak: 0, reward: 1000 },
};

function newState() {
  return {
    init: false,
    hp: 0,
    maxHp: 0,
    ammo: 0,
    ammoCap: 0,
    armor: 0,
    weapon: "PISTOL",
    cover: 0,
    tick: 0,
    score: 0,
    kills: 0,
    shots: 0,
    status: "ACTIVE",
    enemies: [],
    history: [],
  };
}

function findEnemy(state, eid) {
  for (const enemy of state.enemies) {
    if (enemy.id === eid) {
      return enemy;
    }
  }
  return null;
}

function findIndex(state, eid) {
  let pos = 0;
  while (pos < state.enemies.length) {
    if (state.enemies[pos].id === eid) {
      return pos;
    }
    pos += 1;
  }
  return -1;
}

function aliveCount(state) {
  let total = 0;
  for (const enemy of state.enemies) {
    if (enemy.alive) {
      total += 1;
    }
  }
  return total;
}

function deadCount(state) {
  return state.enemies.length - aliveCount(state);
}

function totalThreat(state) {
  let total = 0;
  for (const enemy of state.enemies) {
    if (enemy.alive) {
      total += enemy.threat;
    }
  }
  return total;
}

function copyState(state) {
  const clone = { ...state };
  clone.enemies = state.enemies.map((enemy) => ({ ...enemy }));
  clone.history = [];
  return clone;
}

function restoreState(state, snapshot) {
  for (const key of Object.keys(snapshot)) {
    if (key === "enemies" || key === "history") {
      continue;
    }
    state[key] = snapshot[key];
  }
  state.enemies = snapshot.enemies.map((enemy) => ({ ...enemy }));
}

function isReady(state) {
  return state.init === true;
}

function canSpawn(state) {
  return state.enemies.length < MAX_ENEMIES;
}

module.exports = {
  TYPES, WEAPONS, MAX_ENEMIES, MAX_HISTORY, MAX_TICKS, MAX_HP, MAX_AMMO,
  MAX_ARMOR, WEAPON_STATS, TYPE_STATS, newState, findEnemy, findIndex,
  aliveCount, deadCount, totalThreat, copyState, restoreState, isReady,
  canSpawn,
};
