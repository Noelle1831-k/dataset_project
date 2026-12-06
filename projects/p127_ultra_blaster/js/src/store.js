"use strict";

const HULL_START = 100;
const HULL_CAP = 200;
const FUEL_CAP = 300;
const LEVEL_CAP = 5;

function newEnemy(eid, x, y, hp, value) {
  return { id: eid, x: x, y: y, hp: hp, value: value, alive: true };
}

function initState(width, height, fuel) {
  return {
    tick: 0,
    width: width,
    height: height,
    px: 0,
    py: 0,
    hull: HULL_START,
    fuel: fuel,
    level: 1,
    score: 0,
    credits: 0,
    kills: 0,
    collisions: 0,
    over: false,
    enemies: [],
  };
}

function findEnemy(state, eid) {
  for (let i = 0; i < state.enemies.length; i += 1) {
    if (state.enemies[i].id === eid) {
      return state.enemies[i];
    }
  }
  return null;
}

function aliveEnemies(state) {
  const result = [];
  for (let i = 0; i < state.enemies.length; i += 1) {
    const enemy = state.enemies[i];
    if (enemy.alive) {
      result.push(enemy);
    }
  }
  return result;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function copyEnemy(enemy) {
  return { id: enemy.id, x: enemy.x, y: enemy.y, hp: enemy.hp, value: enemy.value, alive: enemy.alive };
}

function snapshot(state) {
  const copyState = {};
  const keys = Object.keys(state);
  for (let i = 0; i < keys.length; i += 1) {
    const key = keys[i];
    if (key !== "enemies") {
      copyState[key] = state[key];
    }
  }
  const enemies = [];
  for (let i = 0; i < state.enemies.length; i += 1) {
    enemies.push(copyEnemy(state.enemies[i]));
  }
  copyState.enemies = enemies;
  return copyState;
}

function restore(state, snap) {
  const keys = Object.keys(state);
  for (let i = 0; i < keys.length; i += 1) {
    const key = keys[i];
    if (key !== "enemies") {
      state[key] = snap[key];
    }
  }
  state.enemies = [];
  for (let i = 0; i < snap.enemies.length; i += 1) {
    state.enemies.push(copyEnemy(snap.enemies[i]));
  }
}

function countAlive(state) {
  let total = 0;
  for (let i = 0; i < state.enemies.length; i += 1) {
    if (state.enemies[i].alive) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  HULL_START,
  HULL_CAP,
  FUEL_CAP,
  LEVEL_CAP,
  newEnemy,
  initState,
  findEnemy,
  aliveEnemies,
  clamp,
  snapshot,
  restore,
  countAlive,
};
