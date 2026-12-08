"use strict";

/** Insertion-ordered repository of kingdoms plus the global turn clock. */
function createRegistry() {
  const byId = new Map();
  let turn = 0;

  function size() {
    return byId.size;
  }

  function has(kid) {
    return byId.has(kid);
  }

  function add(kingdom) {
    if (byId.has(kingdom.kid)) {
      throw new Error("duplicate");
    }
    byId.set(kingdom.kid, kingdom);
  }

  function get(kid) {
    const kingdom = byId.get(kid);
    return kingdom === undefined ? null : kingdom;
  }

  function remove(kid) {
    const kingdom = byId.get(kid);
    if (kingdom === undefined) {
      return null;
    }
    byId.delete(kid);
    return kingdom;
  }

  function restore(kid, kingdom) {
    byId.set(kid, kingdom);
  }

  function ids() {
    return Array.from(byId.keys());
  }

  function all() {
    return Array.from(byId.values());
  }

  function totals() {
    let gold = 0;
    let grain = 0;
    let troops = 0;
    for (const kingdom of all()) {
      gold += kingdom.gold;
      grain += kingdom.grain;
      troops += kingdom.troops;
    }
    return { gold, grain, troops };
  }

  return {
    size,
    has,
    add,
    get,
    remove,
    restore,
    ids,
    all,
    totals,
    get turn() {
      return turn;
    },
    set turn(value) {
      turn = value;
    },
  };
}

function findByName(registry, house) {
  return registry.all().filter((kingdom) => kingdom.house === house);
}

module.exports = { createRegistry, findByName };
