"use strict";

const { MAX_HEROES, ROLES } = require("./parser");

class Hero {
  constructor(hid, role, atk, dfn, util, name) {
    this.hid = hid;
    this.role = role;
    this.atk = atk;
    this.dfn = dfn;
    this.util = util;
    this.name = name;
  }

  total() {
    return this.atk + this.dfn + this.util;
  }

  copy() {
    return new Hero(this.hid, this.role, this.atk, this.dfn, this.util, this.name);
  }
}

class Store {
  constructor() {
    this.heroes = [];
    this.index = {};
    this.formation = null;
    this.formationScore = 0;
  }

  reset() {
    this.heroes = [];
    this.index = {};
    this.clearFormation();
  }

  clearFormation() {
    this.formation = null;
    this.formationScore = 0;
  }

  count() {
    return this.heroes.length;
  }

  find(hid) {
    const pos = this.index[hid];
    if (pos === undefined) {
      return null;
    }
    return this.heroes[pos];
  }

  reindex() {
    const index = {};
    for (let pos = 0; pos < this.heroes.length; pos += 1) {
      index[this.heroes[pos].hid] = pos;
    }
    this.index = index;
  }

  add(hero) {
    if (this.heroes.length >= MAX_HEROES) {
      return false;
    }
    this.heroes.push(hero);
    this.index[hero.hid] = this.heroes.length - 1;
    this.clearFormation();
    return true;
  }

  remove(hid) {
    const pos = this.index[hid];
    if (pos === undefined) {
      return false;
    }
    this.heroes.splice(pos, 1);
    this.reindex();
    this.clearFormation();
    return true;
  }

  sortedHeroes() {
    const arr = this.heroes.map((hero) => hero.copy());
    arr.sort((left, right) => (left.hid < right.hid ? -1 : left.hid > right.hid ? 1 : 0));
    return arr;
  }

  roleCounts() {
    const counts = [];
    for (let i = 0; i < ROLES.length; i += 1) {
      counts.push(0);
    }
    for (let i = 0; i < ROLES.length; i += 1) {
      for (let j = 0; j < this.heroes.length; j += 1) {
        if (this.heroes[j].role === ROLES[i]) {
          counts[i] += 1;
        }
      }
    }
    return counts;
  }

  snapshot() {
    return this.heroes.map((hero) => hero.copy());
  }

  restore(snap) {
    this.heroes = snap.map((hero) => hero.copy());
    this.reindex();
    this.clearFormation();
  }
}

module.exports = { Hero, Store };
