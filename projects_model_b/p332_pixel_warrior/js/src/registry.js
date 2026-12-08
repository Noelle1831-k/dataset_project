"use strict";

function createRegistry() {
  let store = {};

  function reset(enemies) {
    store = {};
    for (const enemy of enemies) {
      store[enemy.id] = enemy;
    }
  }

  function load(records) {
    store = {};
    for (const enemy of records) {
      store[enemy.id] = { ...enemy };
    }
  }

  function add(enemy) {
    store[enemy.id] = enemy;
  }

  function get(eid) {
    if (Object.prototype.hasOwnProperty.call(store, eid)) {
      return store[eid];
    }
    return undefined;
  }

  function list() {
    return Object.keys(store)
      .map((key) => Number(key))
      .sort((left, right) => left - right)
      .map((id) => store[id]);
  }

  function alive() {
    return list().filter((enemy) => enemy.alive);
  }

  function aliveCount() {
    return list().filter((enemy) => enemy.alive).length;
  }

  function size() {
    return Object.keys(store).length;
  }

  return { reset, load, add, get, list, alive, aliveCount, size };
}

module.exports = { createRegistry };
