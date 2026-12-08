"use strict";

const { clonePlanet, resolveStatus } = require("./domain");

function createRegistry(capacity = 200) {
  const planets = new Map();

  function add(planet) {
    if (planets.has(planet.pid) || planets.size >= capacity) return false;
    planets.set(planet.pid, planet);
    return true;
  }

  function remove(pid) {
    return planets.delete(pid);
  }

  function find(pid) {
    return planets.get(pid) || undefined;
  }

  function count() {
    return planets.size;
  }

  function snapshot() {
    const copy = new Map();
    planets.forEach((planet, pid) => copy.set(pid, clonePlanet(planet)));
    return copy;
  }

  function restore(snapshotMap) {
    planets.clear();
    snapshotMap.forEach((planet, pid) => planets.set(pid, clonePlanet(planet)));
  }

  function sortedPlanets() {
    return [...planets.keys()].sort().map((pid) => planets.get(pid));
  }

  function statusCounts() {
    const totals = { THRIVING: 0, STABLE: 0, FRAGILE: 0, HAZARD: 0 };
    planets.forEach((planet) => {
      totals[resolveStatus(planet)] += 1;
    });
    return totals;
  }

  return { add, remove, find, count, snapshot, restore, sortedPlanets,
    statusCounts };
}

module.exports = { createRegistry };
