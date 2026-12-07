"use strict";

function createRegistry(store) {
  function add(player) {
    if (store.has(player.id)) {
      return false;
    }
    store.set(player.id, player);
    return true;
  }

  function get(id) {
    return store.get(id);
  }

  function has(id) {
    return store.has(id);
  }

  function all() {
    return Array.from(store.values());
  }

  function size() {
    return store.size;
  }

  function totalWage() {
    let total = 0;
    for (const player of store.values()) {
      total += player.wage;
    }
    return total;
  }

  function clear() {
    store.clear();
  }

  return { add, get, has, all, size, totalWage, clear };
}

module.exports = { createRegistry };
