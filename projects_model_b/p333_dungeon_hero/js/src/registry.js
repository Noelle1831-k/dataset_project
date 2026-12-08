// Keyed hero repository with deterministic ordering and counters.

const { copyHero } = require("./domain");

function createRegistry() {
  const heroes = new Map();
  let registrations = 0;
  let actions = 0;
  let rollbacks = 0;

  function add(hero) {
    if (heroes.has(hero.id)) {
      return false;
    }
    heroes.set(hero.id, copyHero(hero));
    registrations += 1;
    return true;
  }

  function get(heroId) {
    return heroes.get(heroId);
  }

  function replace(hero) {
    heroes.set(hero.id, copyHero(hero));
  }

  function count() {
    return heroes.size;
  }

  function ordered() {
    return Array.from(heroes.keys()).sort().map((key) => heroes.get(key));
  }

  function noteAction() {
    actions += 1;
  }

  function noteRollback() {
    rollbacks += 1;
  }

  function counters() {
    return { registrations, actions, rollbacks };
  }

  return { add, count, counters, get, noteAction, noteRollback, ordered, replace };
}

module.exports = { createRegistry };
