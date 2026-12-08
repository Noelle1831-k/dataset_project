"use strict";

function createRegistry() {
  const heroes = new Map();
  const villains = new Map();
  const heroOrder = [];
  const villainOrder = [];

  function addHero(hero) {
    heroes.set(hero.hid, hero);
    heroOrder.push(hero.hid);
  }

  function addVillain(villain) {
    villains.set(villain.vid, villain);
    villainOrder.push(villain.vid);
  }

  function getHero(hid) {
    return heroes.has(hid) ? heroes.get(hid) : undefined;
  }

  function getVillain(vid) {
    return villains.has(vid) ? villains.get(vid) : undefined;
  }

  function heroCount() {
    return heroOrder.length;
  }

  function villainCount() {
    return villainOrder.length;
  }

  function allHeroes() {
    return heroOrder.map((hid) => heroes.get(hid));
  }

  function allVillains() {
    return villainOrder.map((vid) => villains.get(vid));
  }

  function defeatedCount() {
    let total = 0;
    for (const villain of allVillains()) {
      if (villain.hp === 0) total += 1;
    }
    return total;
  }

  return {
    addHero: addHero,
    addVillain: addVillain,
    getHero: getHero,
    getVillain: getVillain,
    heroCount: heroCount,
    villainCount: villainCount,
    allHeroes: allHeroes,
    allVillains: allVillains,
    defeatedCount: defeatedCount,
  };
}

module.exports = { createRegistry: createRegistry };
