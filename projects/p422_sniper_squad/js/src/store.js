"use strict";

// Entity containers, rifle table and state initialization.

const MAX_CAP = 200;
const MAX_TARGETS = 1000000;

const RIFLES = [
  { name: "M40", acc: 72, dmg: 38, rng: 700 },
  { name: "AWM", acc: 88, dmg: 62, rng: 1300 },
  { name: "SR25", acc: 61, dmg: 29, rng: 550 },
  { name: "TAC50", acc: 80, dmg: 75, rng: 1600 },
];

function rifleIndex(name) {
  for (let i = 0; i < RIFLES.length; i += 1) {
    if (RIFLES[i].name === name) {
      return i;
    }
  }
  return -1;
}

function makeTarget(id, name, dist, priority, hp) {
  return {
    id: id,
    name: name,
    dist: dist,
    priority: priority,
    hp: hp,
    maxHp: hp,
    shots: 0,
    hits: 0,
    score: 0,
  };
}

class Game {
  constructor() {
    this.ready = false;
    this.mission = "";
    this.capacity = 0;
    this.baseXp = 0;
    this.targets = [];
    this.byId = new Map();
    this.shots = 0;
    this.hits = 0;
    this.score = 0;
    this.history = [];
  }

  isFull() {
    return this.targets.length >= this.capacity;
  }

  find(id) {
    const target = this.byId.get(id);
    if (target === undefined) {
      return null;
    }
    return target;
  }

  add(target) {
    this.targets.push(target);
    this.byId.set(target.id, target);
  }

  remove(id) {
    if (!this.byId.has(id)) {
      return false;
    }
    this.byId.delete(id);
    const keep = [];
    for (let i = 0; i < this.targets.length; i += 1) {
      if (this.targets[i].id !== id) {
        keep.push(this.targets[i]);
      }
    }
    this.targets = keep;
    return true;
  }

  alive() {
    let count = 0;
    for (let i = 0; i < this.targets.length; i += 1) {
      if (this.targets[i].hp > 0) {
        count += 1;
      }
    }
    return count;
  }

  killed() {
    return this.targets.length - this.alive();
  }
}

module.exports = { MAX_CAP, MAX_TARGETS, RIFLES, rifleIndex, makeTarget, Game };
