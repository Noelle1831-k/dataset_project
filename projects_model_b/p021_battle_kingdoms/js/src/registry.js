"use strict";

const { STATUS_ACTIVE, STATUS_FALLEN, cloneKingdom, power } = require("./domain");

function createRegistry() {
  const store = new Map();
  let tick = 0;

  function size() {
    return store.size;
  }

  function lookup(name) {
    return store.get(name) || undefined;
  }

  function insert(kingdom) {
    if (store.has(kingdom.name)) {
      return false;
    }
    store.set(kingdom.name, kingdom);
    return true;
  }

  function names() {
    return Array.from(store.keys()).sort();
  }

  function all() {
    return names().map((name) => store.get(name));
  }

  function tally() {
    const totals = {
      kingdoms: 0,
      active: 0,
      fallen: 0,
      gold: 0,
      wood: 0,
      stone: 0,
      troops: 0,
      power: 0,
      raidsWon: 0,
      raidsLost: 0,
    };
    for (const kingdom of store.values()) {
      totals.kingdoms += 1;
      if (kingdom.status === STATUS_ACTIVE) {
        totals.active += 1;
      } else if (kingdom.status === STATUS_FALLEN) {
        totals.fallen += 1;
      }
      totals.gold += kingdom.gold;
      totals.wood += kingdom.wood;
      totals.stone += kingdom.stone;
      totals.troops += kingdom.spear + kingdom.archer + kingdom.knight;
      totals.power += power(kingdom);
      totals.raidsWon += kingdom.raidsWon;
      totals.raidsLost += kingdom.raidsLost;
    }
    return totals;
  }

  function snapshot() {
    const frozen = {};
    for (const [name, kingdom] of store.entries()) {
      frozen[name] = cloneKingdom(kingdom);
    }
    return { tick, kingdoms: frozen };
  }

  function restore(frozen) {
    tick = frozen.tick;
    store.clear();
    for (const name of Object.keys(frozen.kingdoms)) {
      store.set(name, cloneKingdom(frozen.kingdoms[name]));
    }
  }

  return {
    get tick() {
      return tick;
    },
    set tick(value) {
      tick = value;
    },
    size,
    lookup,
    insert,
    names,
    all,
    tally,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
