"use strict";

// Indexed building repository with aggregate counters.
const domain = require("./domain");

function createRegistry() {
  let state = {
    active: false, tick: 0, treasury: 0, population: 0,
    happiness: 50, buildings: {},
  };

  function reset(budget) {
    state = domain.newState(budget);
  }

  function isActive() {
    return state.active === true;
  }

  function snapshot() {
    const lots = {};
    for (const ident of Object.keys(state.buildings)) {
      lots[ident] = domain.cloneBuilding(state.buildings[ident]);
    }
    return {
      active: state.active, tick: state.tick, treasury: state.treasury,
      population: state.population, happiness: state.happiness, buildings: lots,
    };
  }

  function restore(snap) {
    const lots = {};
    for (const ident of Object.keys(snap.buildings)) {
      lots[ident] = domain.cloneBuilding(snap.buildings[ident]);
    }
    state = {
      active: snap.active, tick: snap.tick, treasury: snap.treasury,
      population: snap.population, happiness: snap.happiness, buildings: lots,
    };
  }

  function get(ident) {
    return Object.prototype.hasOwnProperty.call(state.buildings, ident)
      ? state.buildings[ident] : undefined;
  }

  function add(building) {
    if (count() >= domain.MAX_BUILDINGS) return false;
    state.buildings[building.ident] = building;
    return true;
  }

  function remove(ident) {
    if (!Object.prototype.hasOwnProperty.call(state.buildings, ident)) return undefined;
    const building = state.buildings[ident];
    delete state.buildings[ident];
    return building;
  }

  function count() {
    return Object.keys(state.buildings).length;
  }

  function ordered() {
    return Object.keys(state.buildings)
      .sort(domain.compareText)
      .map((ident) => state.buildings[ident]);
  }

  function totals() {
    let capacity = 0;
    let jobs = 0;
    let tax = 0;
    let upkeep = 0;
    for (const building of Object.values(state.buildings)) {
      capacity += domain.buildingCapacity(building);
      jobs += domain.buildingJobs(building);
      tax += domain.buildingTax(building);
      upkeep += domain.buildingUpkeep(building);
    }
    return { capacity, jobs, tax, upkeep };
  }

  function kindCounts() {
    const counts = { res: 0, com: 0, ind: 0 };
    for (const building of Object.values(state.buildings)) {
      counts[building.kind] += 1;
    }
    return counts;
  }

  return {
    reset, isActive, snapshot, restore, get, add, remove, count,
    ordered, totals, kindCounts, raw: () => state,
  };
}

module.exports = { createRegistry };
