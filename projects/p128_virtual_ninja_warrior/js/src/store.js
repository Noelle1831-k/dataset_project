"use strict";

const MAX_HISTORY = 64;
const WEAPONS = { KATANA: 14, SHURIKEN: 8, STAFF: 11 };

function new_state() {
  return {
    level: 0,
    energy: 0,
    max_energy: 0,
    stealth: 0,
    position: 0,
    score: 0,
    tick: 0,
    defeated: 0,
    down: 0,
    enemies: [],
    history: [],
  };
}

function rooms_for(level) {
  return 5 * level;
}

function generate_enemies(level) {
  const enemies = [];
  const count = 4 + level;
  for (let index = 0; index < count; index += 1) {
    const hp = 24 + ((index * 17 + level * 11) % 37);
    const armor = (index * 5 + level * 3) % 7;
    const threat = hp * 2 + armor * 3 + (index % 3) * level;
    enemies.push({
      id: index + 1,
      hp: hp,
      max_hp: hp,
      armor: armor,
      threat: threat,
      alive: 1,
    });
  }
  return enemies;
}

function find_enemy(state, enemyId) {
  for (const enemy of state.enemies) {
    if (enemy.id === enemyId) {
      return enemy;
    }
  }
  return null;
}

function alive_enemies(state) {
  const living = [];
  for (const enemy of state.enemies) {
    if (enemy.alive === 1) {
      living.push(enemy);
    }
  }
  return living;
}

function snapshot(state) {
  const saved = Object.assign({}, state);
  saved.enemies = state.enemies.map((enemy) => Object.assign({}, enemy));
  saved.history = [];
  return saved;
}

module.exports = {
  MAX_HISTORY,
  WEAPONS,
  new_state,
  rooms_for,
  generate_enemies,
  find_enemy,
  alive_enemies,
  snapshot,
};
