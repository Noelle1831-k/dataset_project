"use strict";

const { ACTIVE } = require("./domain");

function createRegistry() {
  let ship = null;
  let enemies = {};
  let spawned = 0;
  let initialized = false;

  function reset(nextShip) {
    ship = nextShip;
    enemies = {};
    spawned = 0;
    initialized = true;
  }

  function register(enemy) {
    if (Object.hasOwn(enemies, enemy.ident)) {
      return false;
    }
    enemies[enemy.ident] = enemy;
    spawned += 1;
    return true;
  }

  function lookup(ident) {
    return Object.hasOwn(enemies, ident) ? enemies[ident] : undefined;
  }

  function ordered() {
    return Object.keys(enemies).sort().map((key) => enemies[key]);
  }

  function activeEnemies() {
    return ordered().filter((enemy) => enemy.status === ACTIVE);
  }

  function counters() {
    let active = 0;
    for (const enemy of Object.values(enemies)) {
      if (enemy.status === ACTIVE) {
        active += 1;
      }
    }
    return { active, destroyed: spawned - active };
  }

  function snapshot() {
    return JSON.parse(JSON.stringify({ ship, enemies, spawned, initialized }));
  }

  function restore(snap) {
    ship = snap.ship;
    enemies = snap.enemies;
    spawned = snap.spawned;
    initialized = snap.initialized;
  }

  return {
    reset, register, lookup, ordered, activeEnemies, counters, snapshot, restore,
    get ship() { return ship; },
    get enemies() { return enemies; },
    get spawned() { return spawned; },
    get initialized() { return initialized; },
  };
}

module.exports = { createRegistry };
