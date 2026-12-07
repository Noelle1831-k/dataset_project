"use strict";

function createRegistry() {
  const store = new Map();

  function clear() {
    store.clear();
  }

  function add(player) {
    store.set(player.id, player);
  }

  function get(pid) {
    return store.get(pid) || null;
  }

  function remove(pid) {
    return store.delete(pid);
  }

  function replace(players) {
    store.clear();
    for (const player of players) store.set(player.id, player);
  }

  function allSorted() {
    return Array.from(store.values()).sort((left, right) => {
      if (left.id < right.id) return -1;
      if (left.id > right.id) return 1;
      return 0;
    });
  }

  function count() {
    return store.size;
  }

  function alive() {
    return Array.from(store.values()).filter((player) => player.hp > 0);
  }

  function deadCount() {
    return Array.from(store.values()).filter((player) => player.hp <= 0).length;
  }

  function totalKills() {
    let total = 0;
    for (const player of store.values()) total += player.kills;
    return total;
  }

  return { clear, add, get, remove, replace, allSorted, count, alive, deadCount, totalKills };
}

module.exports = { createRegistry };
