"use strict";

const { DomainError } = require("./domain");

function cloneHero(hero) {
  return {
    heroId: hero.heroId,
    role: hero.role,
    power: hero.power,
    synergy: hero.synergy,
    registeredStep: hero.registeredStep,
  };
}

function createRegistry(initial = {}) {
  const heroes = {};
  for (const heroId of Object.keys(initial)) {
    heroes[heroId] = cloneHero(initial[heroId]);
  }

  function add(hero) {
    if (Object.hasOwn(heroes, hero.heroId)) {
      throw new DomainError("ERR DUPLICATE");
    }
    heroes[hero.heroId] = cloneHero(hero);
    return hero;
  }

  function requireHero(heroId) {
    if (!Object.hasOwn(heroes, heroId)) {
      throw new DomainError("ERR NOT_FOUND");
    }
    return heroes[heroId];
  }

  function update(heroId, power, synergy) {
    const hero = requireHero(heroId);
    if (power !== undefined) {
      hero.power = power;
    }
    if (synergy !== undefined) {
      hero.synergy = synergy;
    }
    return hero;
  }

  function remove(heroId) {
    const hero = requireHero(heroId);
    delete heroes[heroId];
    return hero;
  }

  function countRole(role) {
    return Object.values(heroes).filter((hero) => hero.role === role).length;
  }

  function identifiers() {
    return Object.keys(heroes).sort();
  }

  function has(heroId) {
    return Object.hasOwn(heroes, heroId);
  }

  function size() {
    return Object.keys(heroes).length;
  }

  function snapshot() {
    const copy = {};
    for (const heroId of Object.keys(heroes)) {
      copy[heroId] = cloneHero(heroes[heroId]);
    }
    return copy;
  }

  return {
    add,
    require: requireHero,
    update,
    remove,
    countRole,
    identifiers,
    has,
    size,
    snapshot,
  };
}

module.exports = { createRegistry };
