"use strict";

const CAPACITY = 200;

class Monster {
  constructor(mid, name, family, tier, hp, atk, dfn, reward, weakness) {
    this.mid = mid;
    this.name = name;
    this.family = family;
    this.tier = tier;
    this.hp = hp;
    this.atk = atk;
    this.dfn = dfn;
    this.reward = reward;
    this.weakness = weakness;
    this.defeated = false;
  }
}

function newState() {
  const items = [];
  const index = new Map();
  return {
    items: items,
    index: index,
    totalReward: 0,
    defeats: 0,
    version: 0,
  };
}

function threatScore(mon) {
  const tenth = Math.floor(mon.hp / 10);
  return mon.atk * 3 + mon.dfn * 2 + mon.tier * 10 + tenth;
}

function count(state) {
  return state.items.length;
}

function isFull(state) {
  return state.items.length >= CAPACITY;
}

function find(state, mid) {
  const mon = state.index.get(mid);
  if (mon === undefined) {
    return null;
  }
  return mon;
}

function insert(state, mon) {
  state.items.push(mon);
  state.index.set(mon.mid, mon);
}

function remove(state, mid) {
  const mon = state.index.get(mid);
  if (mon === undefined) {
    return null;
  }
  state.index.delete(mid);
  const items = state.items;
  for (let pos = 0; pos < items.length; pos += 1) {
    if (items[pos].mid === mid) {
      items.splice(pos, 1);
      break;
    }
  }
  return mon;
}

module.exports = {
  CAPACITY: CAPACITY,
  Monster: Monster,
  newState: newState,
  threatScore: threatScore,
  count: count,
  isFull: isFull,
  find: find,
  insert: insert,
  remove: remove,
};
