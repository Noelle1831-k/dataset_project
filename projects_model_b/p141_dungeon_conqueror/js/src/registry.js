"use strict";

const domain = require("./domain");

function createRegistry() {
  // Indexed hero store keyed by numeric id; owns the run's depth budget.
  const heroes = new Map();
  const state = { nextId: 1, depth: 10 };

  function clear(depth) {
    // Wipe the roster and restart id allocation.
    heroes.clear();
    state.nextId = 1;
    state.depth = depth === undefined ? 10 : depth;
  }

  function add(name, klass) {
    // Register a hero unless the roster is at capacity.
    if (heroes.size >= domain.MAX_HEROES) {
      return null;
    }
    const hero = domain.buildHero(state.nextId, name, klass);
    heroes.set(hero.hid, hero);
    state.nextId += 1;
    return hero;
  }

  function get(hid) {
    // Lookup helper returning undefined for unknown ids.
    return heroes.get(hid);
  }

  function remove(hid) {
    // Delete helper used by churn tooling.
    return heroes.delete(hid);
  }

  function all() {
    // Ascending id order keeps output canonical across languages.
    const ids = Array.from(heroes.keys()).sort((a, b) => a - b);
    return ids.map((hid) => heroes.get(hid));
  }

  function count() {
    return heroes.size;
  }

  function totalGold() {
    // Party-wide gold accumulator.
    let total = 0;
    all().forEach((hero) => {
      total += hero.gold;
    });
    return total;
  }

  function isFull() {
    return heroes.size >= domain.MAX_HEROES;
  }

  function exportSnapshot() {
    // Deep-enough copy: rows hold primitives only.
    return {
      rows: all().map((hero) => domain.snapshotOf(hero)),
      nextId: state.nextId,
      depth: state.depth,
    };
  }

  function loadSnapshot(snapshot) {
    // Restore state from a journal frame.
    heroes.clear();
    snapshot.rows.forEach((row) => {
      const hero = domain.restoreHero(row);
      heroes.set(hero.hid, hero);
    });
    state.nextId = snapshot.nextId;
    state.depth = snapshot.depth;
  }

  return {
    state,
    clear,
    add,
    get,
    remove,
    all,
    count,
    totalGold,
    isFull,
    exportSnapshot,
    loadSnapshot,
  };
}

module.exports = { createRegistry };
