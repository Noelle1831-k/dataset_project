"use strict";

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function find(entityId) {
    return items.get(entityId);
  }

  function contains(entityId) {
    return items.has(entityId);
  }

  function add(entity) {
    if (items.has(entity.id)) {
      return false;
    }
    items.set(entity.id, entity);
    return true;
  }

  function replace(entity) {
    if (!items.has(entity.id)) {
      return false;
    }
    items.set(entity.id, entity);
    return true;
  }

  function remove(entityId) {
    return items.delete(entityId);
  }

  function entities() {
    return Array.from(items.values());
  }

  function totals() {
    let revenue = 0;
    let cost = 0;
    for (const entity of items.values()) {
      revenue += entity.revenue;
      cost += entity.cost;
    }
    return { revenue, cost };
  }

  function lossCount() {
    let losses = 0;
    for (const entity of items.values()) {
      if (entity.profit < 0) {
        losses += 1;
      }
    }
    return losses;
  }

  return { count, find, contains, add, replace, remove, entities, totals, lossCount };
}

module.exports = { createRegistry };
