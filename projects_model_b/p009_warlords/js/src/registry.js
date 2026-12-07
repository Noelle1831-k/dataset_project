"use strict";
// Map-backed repository with capacity and active-entity projections.
const CAPACITY = 64;

function createRegistry() {
  const store = new Map();

  function add(entity) {
    if (store.size >= CAPACITY || store.has(entity.ident)) {
      return false;
    }
    store.set(entity.ident, entity);
    return true;
  }

  function get(ident) {
    return store.get(ident);
  }

  function remove(ident) {
    return store.delete(ident);
  }

  function replace(entity) {
    if (!store.has(entity.ident)) {
      return false;
    }
    store.set(entity.ident, entity);
    return true;
  }

  function allEntries() {
    return Array.from(store.values());
  }

  function activeEntries() {
    return allEntries().filter((entity) => entity.active === true);
  }

  function count() {
    return store.size;
  }

  function activeCount() {
    let total = 0;
    for (const entity of store.values()) {
      if (entity.active === true) {
        total += 1;
      }
    }
    return total;
  }

  function hasCapacity() {
    return store.size < CAPACITY;
  }

  return {
    add, get, remove, replace, allEntries, activeEntries,
    count, activeCount, hasCapacity,
  };
}

module.exports = { CAPACITY, createRegistry };
