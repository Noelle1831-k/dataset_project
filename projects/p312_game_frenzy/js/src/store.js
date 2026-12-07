"use strict";

const START_POINTS = 10;
const MAX_FIGHTERS = 128;

const WEAPONS = {
  blade: { mult: 10000, cost: 10, unlock: 0 },
  spear: { mult: 12500, cost: 18, unlock: 8 },
  axe: { mult: 15000, cost: 25, unlock: 12 },
  cannon: { mult: 20000, cost: 40, unlock: 20 },
};

class Fighter {
  constructor(fid, hp, atk, defense, energy) {
    this.fid = fid;
    this.hp = hp;
    this.maxHp = hp;
    this.atk = atk;
    this.defense = defense;
    this.energy = energy === undefined ? 100 : energy;
    this.score = 0;
    this.kills = 0;
    this.alive = true;
  }

  clone() {
    const twin = new Fighter(this.fid, this.hp, this.atk, this.defense, this.energy);
    twin.maxHp = this.maxHp;
    twin.score = this.score;
    twin.kills = this.kills;
    twin.alive = this.alive;
    return twin;
  }
}

class World {
  constructor() {
    this.fighters = [];
    this.points = START_POINTS;
    this.unlocked = ["blade"];
    this.snapshots = [];
  }

  clear() {
    this.fighters = [];
    this.points = START_POINTS;
    this.unlocked = ["blade"];
    this.snapshots = [];
  }

  find(fid) {
    if (fid === undefined || fid === null) {
      return undefined;
    }
    for (let index = 0; index < this.fighters.length; index += 1) {
      if (this.fighters[index].fid === fid) {
        return this.fighters[index];
      }
    }
    return undefined;
  }

  add(fighter) {
    if (this.fighters.length >= MAX_FIGHTERS) {
      return false;
    }
    this.fighters.push(fighter);
    return true;
  }

  owns(weapon) {
    return this.unlocked.indexOf(weapon) >= 0;
  }
}

module.exports = { START_POINTS, MAX_FIGHTERS, WEAPONS, Fighter, World };
