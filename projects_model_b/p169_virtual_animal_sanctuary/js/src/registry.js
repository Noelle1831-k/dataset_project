"use strict";

const { ACTIVE, RELEASED, cloneAnimal } = require("./domain");

function createRegistry() {
  const animals = new Map();
  const order = [];
  const occupancy = new Map();
  let active = 0;
  let released = 0;

  function add(animal) {
    if (animals.has(animal.ident)) {
      return false;
    }
    animals.set(animal.ident, animal);
    order.push(animal.ident);
    active += 1;
    occupancy.set(animal.habitat, (occupancy.get(animal.habitat) || 0) + 1);
    return true;
  }

  function get(ident) {
    return animals.get(ident);
  }

  function known(ident) {
    return animals.has(ident);
  }

  function all() {
    return Array.from(animals.values());
  }

  function occupancyOf(habitat) {
    return occupancy.get(habitat) || 0;
  }

  function markReleased(animal) {
    if (animal.status !== ACTIVE) {
      return false;
    }
    animal.status = RELEASED;
    active -= 1;
    released += 1;
    occupancy.set(animal.habitat, (occupancy.get(animal.habitat) || 0) - 1);
    return true;
  }

  function snapshot() {
    const table = new Map();
    for (const entry of animals) {
      table.set(entry[0], cloneAnimal(entry[1]));
    }
    return {
      table,
      order: order.slice(),
      active,
      released,
      occupancy: new Map(occupancy),
    };
  }

  function restore(state) {
    animals.clear();
    for (const entry of state.table) {
      animals.set(entry[0], entry[1]);
    }
    order.length = 0;
    for (let index = 0; index < state.order.length; index += 1) {
      order.push(state.order[index]);
    }
    occupancy.clear();
    for (const entry of state.occupancy) {
      occupancy.set(entry[0], entry[1]);
    }
    active = state.active;
    released = state.released;
  }

  function size() {
    return animals.size;
  }

  function activeCount() {
    return active;
  }

  function releasedCount() {
    return released;
  }

  return { add, get, known, all, occupancyOf, markReleased, snapshot, restore,
    size, activeCount, releasedCount };
}

module.exports = { createRegistry };
