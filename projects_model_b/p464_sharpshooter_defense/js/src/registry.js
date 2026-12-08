"use strict";

function cloneSniper(sniper) {
  return Object.assign({}, sniper);
}

function cloneEnemy(enemy) {
  return Object.assign({}, enemy);
}

function cloneMap(source, cloner) {
  const copy = new Map();
  for (const [key, value] of source) {
    copy.set(key, cloner(value));
  }
  return copy;
}

function createRegistry() {
  const registry = {
    inited: false,
    baseHp: 0,
    maxTicks: 0,
    ticks: 0,
    snipers: new Map(),
    enemies: new Map(),
    eliminated: 0,
    breached: 0
  };

  registry.reset = function reset(baseHp, maxTicks) {
    registry.inited = baseHp > 0;
    registry.baseHp = baseHp;
    registry.maxTicks = maxTicks;
    registry.ticks = 0;
    registry.snipers = new Map();
    registry.enemies = new Map();
    registry.eliminated = 0;
    registry.breached = 0;
  };

  registry.hasId = function hasId(ident) {
    return registry.snipers.has(ident) || registry.enemies.has(ident);
  };

  registry.addSniper = function addSniper(sniper) {
    registry.snipers.set(sniper.ident, sniper);
  };

  registry.addEnemy = function addEnemy(enemy) {
    registry.enemies.set(enemy.ident, enemy);
  };

  registry.getSniper = function getSniper(ident) {
    return registry.snipers.get(ident);
  };

  registry.getEnemy = function getEnemy(ident) {
    return registry.enemies.get(ident);
  };

  registry.activeEnemies = function activeEnemies() {
    const rows = [];
    for (const enemy of registry.enemies.values()) {
      if (enemy.active) {
        rows.push(enemy);
      }
    }
    return rows;
  };

  registry.snapshot = function snapshot() {
    return {
      inited: registry.inited,
      baseHp: registry.baseHp,
      maxTicks: registry.maxTicks,
      ticks: registry.ticks,
      snipers: cloneMap(registry.snipers, cloneSniper),
      enemies: cloneMap(registry.enemies, cloneEnemy),
      eliminated: registry.eliminated,
      breached: registry.breached
    };
  };

  registry.restore = function restore(snapshot) {
    registry.inited = snapshot.inited;
    registry.baseHp = snapshot.baseHp;
    registry.maxTicks = snapshot.maxTicks;
    registry.ticks = snapshot.ticks;
    registry.snipers = cloneMap(snapshot.snipers, cloneSniper);
    registry.enemies = cloneMap(snapshot.enemies, cloneEnemy);
    registry.eliminated = snapshot.eliminated;
    registry.breached = snapshot.breached;
  };

  registry.reset(0, 0);
  return registry;
}

module.exports = { createRegistry };
