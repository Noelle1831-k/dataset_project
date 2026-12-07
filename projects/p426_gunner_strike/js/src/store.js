"use strict";

const MAX_ENEMIES = 12;
const MAX_HISTORY = 20;
const X_LIMIT = 500;

function newState() {
  return {
    init: false,
    hp: 0,
    maxhp: 0,
    ammo: 0,
    score: 0,
    tick: 0,
    x: 0,
    kills: 0,
    combo: 0,
    best: 0,
    power: 0,
    armor: 0,
    ammo_up: 0,
    enemies: [],
    history: [],
  };
}

function resetState(state, hp, ammo) {
  state.init = true;
  state.hp = hp;
  state.maxhp = hp;
  state.ammo = ammo;
  state.score = 0;
  state.tick = 0;
  state.x = 0;
  state.kills = 0;
  state.combo = 0;
  state.best = 0;
  state.power = 0;
  state.armor = 0;
  state.ammo_up = 0;
  state.enemies = [];
  state.history = [];
}

function findEnemy(state, eid) {
  const enemies = state.enemies;
  for (let i = 0; i < enemies.length; i += 1) {
    if (enemies[i].id === eid) {
      return i;
    }
  }
  return -1;
}

function addEnemy(state, eid, hp, armor, reward) {
  const record = {
    id: eid,
    hp: hp,
    maxhp: hp,
    armor: armor,
    reward: reward,
    alive: true,
  };
  state.enemies.push(record);
  return state.enemies.length - 1;
}

function rosterSize(state) {
  return state.enemies.length;
}

function aliveCount(state) {
  let count = 0;
  for (const record of state.enemies) {
    if (record.alive) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  MAX_ENEMIES,
  MAX_HISTORY,
  X_LIMIT,
  newState,
  resetState,
  findEnemy,
  addEnemy,
  rosterSize,
  aliveCount,
};
