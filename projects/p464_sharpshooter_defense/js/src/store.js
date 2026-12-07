"use strict";

// State containers, entity indexing and snapshot cloning.

const MAX_UNITS = 8;

class State {
  constructor() {
    this.inited = false;
    this.w = 0;
    this.h = 0;
    this.baseHp = 0;
    this.baseMax = 0;
    this.credits = 0;
    this.tick = 0;
    this.spawnIndex = 0;
    this.nextEnemy = 1;
    this.units = [];
    this.enemies = [];
    this.shots = 0;
    this.hits = 0;
    this.kills = 0;
    this.leaks = 0;
  }

  reset(w, h, baseHp, credits) {
    this.inited = true;
    this.w = w;
    this.h = h;
    this.baseHp = baseHp;
    this.baseMax = baseHp;
    this.credits = credits;
    this.tick = 0;
    this.spawnIndex = 0;
    this.nextEnemy = 1;
    this.units = [];
    this.enemies = [];
    this.shots = 0;
    this.hits = 0;
    this.kills = 0;
    this.leaks = 0;
  }

  clone() {
    const copy = new State();
    copy.inited = this.inited;
    copy.w = this.w;
    copy.h = this.h;
    copy.baseHp = this.baseHp;
    copy.baseMax = this.baseMax;
    copy.credits = this.credits;
    copy.tick = this.tick;
    copy.spawnIndex = this.spawnIndex;
    copy.nextEnemy = this.nextEnemy;
    copy.shots = this.shots;
    copy.hits = this.hits;
    copy.kills = this.kills;
    copy.leaks = this.leaks;
    for (let i = 0; i < this.units.length; i += 1) {
      const u = this.units[i];
      copy.units.push({
        id: u.id,
        x: u.x,
        y: u.y,
        rifleIdx: u.rifleIdx,
        power: u.power,
        reach: u.reach,
        acc: u.acc,
        level: u.level,
        kills: u.kills,
        shots: u.shots,
        hits: u.hits,
        seed: u.seed,
      });
    }
    for (let i = 0; i < this.enemies.length; i += 1) {
      const e = this.enemies[i];
      copy.enemies.push({
        id: e.id,
        x: e.x,
        y: e.y,
        hp: e.hp,
        maxHp: e.maxHp,
      });
    }
    return copy;
  }

  findUnit(uid) {
    for (let i = 0; i < this.units.length; i += 1) {
      if (this.units[i].id === uid) {
        return this.units[i];
      }
    }
    return null;
  }

  findEnemy(eid) {
    for (let i = 0; i < this.enemies.length; i += 1) {
      if (this.enemies[i].id === eid) {
        return this.enemies[i];
      }
    }
    return null;
  }

  tileTaken(x, y) {
    for (let i = 0; i < this.units.length; i += 1) {
      if (this.units[i].x === x && this.units[i].y === y) {
        return true;
      }
    }
    return false;
  }

  atCapacity() {
    return this.units.length >= MAX_UNITS;
  }
}

function newState() {
  return new State();
}

module.exports = { State, newState };
