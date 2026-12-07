"use strict";

const { MAX_HISTORY } = require("./parser");

function cloneHero(hero) {
  return {
    id: hero.id,
    atk: hero.atk,
    def: hero.def,
    hp: hero.hp,
    maxhp: hero.maxhp,
    pos: hero.pos,
    score: hero.score,
    alive: hero.alive,
    bag: hero.bag.slice(),
  };
}

function cloneState(state) {
  const copy = {
    inited: state.inited,
    n: state.n,
    danger: state.danger.slice(),
    loot: state.loot.slice(),
    chamberItem: state.chamberItem.slice(),
    cleared: state.cleared.slice(),
    heroes: state.heroes.map(cloneHero),
    lootTotal: state.lootTotal,
    moves: state.moves,
  };
  return copy;
}

function restoreState(state, snapshot) {
  state.inited = snapshot.inited;
  state.n = snapshot.n;
  state.danger = snapshot.danger.slice();
  state.loot = snapshot.loot.slice();
  state.chamberItem = snapshot.chamberItem.slice();
  state.cleared = snapshot.cleared.slice();
  state.lootTotal = snapshot.lootTotal;
  state.moves = snapshot.moves;
  state.heroes = snapshot.heroes.map(cloneHero);
}

function pushHistory(hist, state) {
  hist.push(cloneState(state));
  while (hist.length > MAX_HISTORY) {
    hist.shift();
  }
}

function rollback(hist, state, count) {
  let applied = 0;
  while (applied < count && hist.length > 0) {
    const snapshot = hist.pop();
    restoreState(state, snapshot);
    applied += 1;
  }
  return applied;
}

module.exports = { cloneHero, cloneState, restoreState, pushHistory, rollback };
