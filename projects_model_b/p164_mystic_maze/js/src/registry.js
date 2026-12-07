"use strict";

const { cloneHero } = require("./domain");

function createRegistry() {
  const heroes = new Map();

  return {
    add(hero) {
      heroes.set(hero.id, hero);
    },
    find(heroId) {
      const hero = heroes.get(heroId);
      return hero === undefined ? null : hero;
    },
    has(heroId) {
      return heroes.has(heroId);
    },
    count() {
      return heroes.size;
    },
    heroes() {
      return Array.from(heroes.values());
    },
    snapshot() {
      return Array.from(heroes.values()).map((hero) => cloneHero(hero));
    },
    restore(list) {
      heroes.clear();
      for (const hero of list) {
        heroes.set(hero.id, cloneHero(hero));
      }
    },
  };
}

module.exports = { createRegistry };
