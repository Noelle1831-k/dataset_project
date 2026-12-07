"use strict";

const CAPACITY = 64;
const UNDO_LIMIT = 128;
const FLAG_ZONE = 4;
const MAX_HP = 9999;

class Fighter {
  constructor(fid, team, hp, atk, armor, speed) {
    this.id = fid;
    this.team = team;
    this.maxhp = hp;
    this.hp = hp;
    this.atk = atk;
    this.armor = armor;
    this.speed = speed;
    this.zone = 1;
    this.score = 0;
    this.elims = 0;
    this.guards = 0;
  }

  alive() {
    return this.hp > 0;
  }

  clone() {
    const copy = new Fighter(this.id, this.team, this.maxhp, this.atk, this.armor, this.speed);
    copy.hp = this.hp;
    copy.zone = this.zone;
    copy.score = this.score;
    copy.elims = this.elims;
    copy.guards = this.guards;
    return copy;
  }
}

class Store {
  constructor() {
    this.reset();
  }

  reset() {
    this.mode = "-";
    this.tick = 0;
    this.budget = 0;
    this.flag = 0;
    this.redCaps = 0;
    this.blueCaps = 0;
    this.totalDmg = 0;
    this.fighters = [];
  }

  find(fid) {
    for (let i = 0; i < this.fighters.length; i += 1) {
      if (this.fighters[i].id === fid) {
        return this.fighters[i];
      }
    }
    return null;
  }

  append(unit) {
    if (this.fighters.length >= CAPACITY) {
      return false;
    }
    this.fighters.push(unit);
    return true;
  }

  aliveCount(team) {
    let total = 0;
    for (const unit of this.fighters) {
      if (unit.alive() && unit.team === team) {
        total += 1;
      }
    }
    return total;
  }

  teamScore(team) {
    let total = 0;
    for (const unit of this.fighters) {
      if (unit.team === team) {
        total += unit.score;
      }
    }
    return total;
  }

  snapshot() {
    return {
      mode: this.mode,
      tick: this.tick,
      budget: this.budget,
      flag: this.flag,
      redCaps: this.redCaps,
      blueCaps: this.blueCaps,
      totalDmg: this.totalDmg,
      fighters: this.fighters.map((unit) => unit.clone()),
    };
  }

  restore(snap) {
    this.mode = snap.mode;
    this.tick = snap.tick;
    this.budget = snap.budget;
    this.flag = snap.flag;
    this.redCaps = snap.redCaps;
    this.blueCaps = snap.blueCaps;
    this.totalDmg = snap.totalDmg;
    this.fighters = snap.fighters.map((unit) => unit.clone());
  }
}

module.exports = { CAPACITY, UNDO_LIMIT, FLAG_ZONE, MAX_HP, Fighter, Store };
