"use strict";

const { MAX_NINJAS, cloneNinja } = require("./domain");

function createRegistry() {
  return { ninjas: new Map(), duels: [] };
}

function addNinja(registry, ninja) {
  if (registry.ninjas.size >= MAX_NINJAS) {
    return false;
  }
  registry.ninjas.set(ninja.id, ninja);
  return true;
}

function getNinja(registry, id) {
  return registry.ninjas.get(id);
}

function allNinjas(registry) {
  return Array.from(registry.ninjas.values()).sort(function (left, right) {
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
}

function findDuel(registry, id) {
  return registry.duels.find(function (duel) {
    return duel.a === id || duel.b === id;
  });
}

function closeDuel(registry, id) {
  registry.duels = registry.duels.filter(function (duel) {
    return duel.a !== id && duel.b !== id;
  });
}

function countStatus(registry, status) {
  return allNinjas(registry).filter(function (ninja) {
    return ninja.status === status;
  }).length;
}

function cloneRegistry(registry) {
  return {
    ninjas: allNinjas(registry).map(cloneNinja),
    duels: registry.duels.map(function (duel) {
      return { a: duel.a, b: duel.b, tick: duel.tick };
    })
  };
}

function restoreRegistry(registry, state) {
  registry.ninjas = new Map();
  for (const ninja of state.ninjas) {
    registry.ninjas.set(ninja.id, cloneNinja(ninja));
  }
  registry.duels = state.duels.map(function (duel) {
    return { a: duel.a, b: duel.b, tick: duel.tick };
  });
}

function totalWins(registry) {
  return allNinjas(registry).reduce(function (sum, ninja) {
    return sum + ninja.wins;
  }, 0);
}

module.exports = {
  createRegistry, addNinja, getNinja, allNinjas, findDuel, closeDuel,
  countStatus, cloneRegistry, restoreRegistry, totalWins
};
