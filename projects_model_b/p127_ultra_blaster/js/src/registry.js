/* Indexed enemy repository exposed through a factory closure. */
"use strict";

const { cloneEnemies } = require("./domain");

function createRegistry() {
  let items = new Map();

  function reset() {
    items = new Map();
  }

  function add(enemy) {
    if (items.has(enemy.id)) {
      return false;
    }
    items.set(enemy.id, { ...enemy });
    return true;
  }

  function get(identifier) {
    return items.get(identifier);
  }

  function contains(identifier) {
    return items.has(identifier);
  }

  function ordered() {
    return Array.from(items.keys())
      .sort()
      .map((key) => items.get(key));
  }

  function size() {
    return items.size;
  }

  function aliveCount() {
    let total = 0;
    for (const enemy of items.values()) {
      if (enemy.hull > 0) {
        total += 1;
      }
    }
    return total;
  }

  function destroyedCount() {
    return size() - aliveCount();
  }

  function snapshot() {
    return cloneEnemies(ordered());
  }

  function restore(enemies) {
    reset();
    for (const enemy of enemies) {
      items.set(enemy.id, { ...enemy });
    }
  }

  return { reset, add, get, contains, ordered, size, aliveCount, destroyedCount, snapshot, restore };
}

module.exports = { createRegistry };
