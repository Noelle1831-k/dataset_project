"use strict";

const { MAX_CHAMBERS, MAX_HEROES } = require("./parser");

function newState() {
  return {
    inited: false,
    n: 0,
    danger: [],
    loot: [],
    chamberItem: [],
    cleared: [],
    heroes: [],
    lootTotal: 0,
    moves: 0,
  };
}

function findHero(state, heroId) {
  for (let i = 0; i < state.heroes.length; i++) {
    if (state.heroes[i].id === heroId) {
      return state.heroes[i];
    }
  }
  return null;
}

function addHero(state, heroId, atk, defense, hp) {
  if (heroId < 1 || heroId > MAX_HEROES) {
    return null;
  }
  if (findHero(state, heroId) !== null) {
    return null;
  }
  const hero = {
    id: heroId,
    atk: atk,
    def: defense,
    hp: hp,
    maxhp: hp,
    pos: 1,
    score: 0,
    alive: 1,
    bag: [0, 0, 0],
  };
  state.heroes.push(hero);
  return hero;
}

function initMaze(state, n) {
  if (n < 1 || n > MAX_CHAMBERS) {
    return false;
  }
  state.n = n;
  state.danger = [];
  state.loot = [];
  state.chamberItem = [];
  state.cleared = [];
  for (let i = 1; i <= n; i++) {
    state.danger.push(((i * i) % 9) + 1);
    state.loot.push(((i * 3) % 7) + 1);
    state.chamberItem.push(i % 3);
    state.cleared.push(0);
  }
  state.heroes = [];
  state.lootTotal = 0;
  state.moves = 0;
  state.inited = true;
  addHero(state, 1, 5, 3, 40);
  return true;
}

function clampPosition(state, pos) {
  if (pos < 1) {
    return 1;
  }
  if (pos > state.n) {
    return state.n;
  }
  return pos;
}

function countCleared(state) {
  let total = 0;
  for (let i = 0; i < state.cleared.length; i++) {
    if (state.cleared[i]) {
      total += 1;
    }
  }
  return total;
}

function livingHp(state) {
  let total = 0;
  for (let i = 0; i < state.heroes.length; i++) {
    if (state.heroes[i].alive) {
      total += state.heroes[i].hp;
    }
  }
  return total;
}

module.exports = {
  newState,
  findHero,
  addHero,
  initMaze,
  clampPosition,
  countCleared,
  livingHp,
};
