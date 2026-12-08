"use strict";
// Indexed fighter repository with detached snapshot support.
const domain = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();

  function reset() {
    items.clear();
  }

  function add(fighter) {
    items.set(fighter.id, fighter);
  }

  function find(id) {
    return items.get(id) || null;
  }

  function all() {
    return Array.from(items.values()).sort((a, b) => compareIds(a.id, b.id));
  }

  function count() {
    return items.size;
  }

  function snapshot() {
    return all().map((fighter) => domain.cloneFighter(fighter));
  }

  function restore(fighters) {
    items.clear();
    for (const fighter of fighters) {
      items.set(fighter.id, domain.cloneFighter(fighter));
    }
  }

  function activeCount() {
    let total = 0;
    for (const fighter of items.values()) {
      if (domain.active(fighter)) total += 1;
    }
    return total;
  }

  return { reset, add, find, all, count, snapshot, restore, activeCount };
}

module.exports = { createRegistry, compareIds };
