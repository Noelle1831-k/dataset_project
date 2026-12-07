"use strict";

const { sightingValue, sightingToState, sightingFromState } = require("./domain");

function createRegistry() {
  let byId = new Map();

  function clear() {
    byId = new Map();
  }

  function has(ident) {
    return byId.has(ident);
  }

  function add(sighting) {
    if (byId.has(sighting.id)) return false;
    byId.set(sighting.id, sighting);
    return true;
  }

  function get(ident) {
    return byId.get(ident);
  }

  function all() {
    return Array.from(byId.values());
  }

  function count() {
    return byId.size;
  }

  function totalValue() {
    let total = 0;
    for (const sighting of byId.values()) {
      total += sightingValue(sighting.species, sighting.count, sighting.distance);
    }
    return total;
  }

  function conservedCount() {
    return all().filter((item) => item.conservation > 0).length;
  }

  function photographedCount() {
    return all().filter((item) => item.photos > 0).length;
  }

  function toState() {
    return all().map((item) => sightingToState(item));
  }

  function restore(states) {
    byId = new Map();
    for (const state of states) {
      const item = sightingFromState(state);
      byId.set(item.id, item);
    }
  }

  return { clear, has, add, get, all, count, totalValue,
    conservedCount, photographedCount, toState, restore };
}

module.exports = { createRegistry };
