const MAX_HEROES = 256;

function makeHero(id, name, power, energy) {
  return {
    id,
    name,
    power,
    energy,
    wins: 0,
    losses: 0,
    score: 0,
    streak: 0,
    active: true,
  };
}

function cloneHero(hero) {
  return {
    id: hero.id,
    name: hero.name,
    power: hero.power,
    energy: hero.energy,
    wins: hero.wins,
    losses: hero.losses,
    score: hero.score,
    streak: hero.streak,
    active: hero.active,
  };
}

function makeStore() {
  return { heroes: [], index: Object.create(null), epoch: 0 };
}

function resetStore(store) {
  store.heroes = [];
  store.index = Object.create(null);
  store.epoch += 1;
}

function snapshotStore(store) {
  return store.heroes.map(cloneHero);
}

function restoreStore(store, saved) {
  store.heroes = saved.map(cloneHero);
  store.index = Object.create(null);
  for (const hero of store.heroes) {
    store.index[hero.id] = hero;
  }
  store.epoch += 1;
}

function getHero(store, id) {
  const hero = store.index[id];
  return hero === undefined ? null : hero;
}

function addHero(store, hero) {
  if (store.heroes.length >= MAX_HEROES || store.index[hero.id] !== undefined) {
    return false;
  }
  store.heroes.push(hero);
  store.index[hero.id] = hero;
  return true;
}

function activeHeroes(store) {
  return store.heroes.filter((hero) => hero.active);
}

function heroCount(store) {
  return store.heroes.length;
}

module.exports = {
  MAX_HEROES,
  makeHero,
  cloneHero,
  makeStore,
  resetStore,
  snapshotStore,
  restoreStore,
  getHero,
  addHero,
  activeHeroes,
  heroCount,
};
