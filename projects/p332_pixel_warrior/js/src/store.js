"use strict";

// Mutable arena state, entity records and snapshot based restoration.

const TYPES = ["grunt", "brute", "elite"];
const TYPE_BASE = { grunt: 10, brute: 25, elite: 40 };
const WEAPONS = ["blade", "axe", "bow"];
const MAX_ENEMIES = 200;
const MAX_LEVEL = 5;
const START_ATK = 5;
const START_COINS = 200;

function emptyWeapons() {
  return { blade: 0, axe: 0, bow: 0 };
}

class Enemy {
  constructor(eid, etype, hp, atk, wave) {
    this.eid = eid;
    this.etype = etype;
    this.hp = hp;
    this.maxHp = hp;
    this.atk = atk;
    this.wave = wave;
  }
}

class Game {
  constructor() {
    this.started = false;
    this.wave = 0;
    this.maxWaves = 0;
    this.hp = 0;
    this.maxHp = 0;
    this.atk = START_ATK;
    this.score = 0;
    this.coins = 0;
    this.enemies = [];
    this.weapons = emptyWeapons();
  }

  reset(maxWaves, hp) {
    this.started = true;
    this.wave = 1;
    this.maxWaves = maxWaves;
    this.hp = hp;
    this.maxHp = hp;
    this.atk = START_ATK;
    this.score = 0;
    this.coins = START_COINS;
    this.enemies = [];
    this.weapons = emptyWeapons();
  }

  mode() {
    if (!this.started) {
      return "idle";
    }
    if (this.hp <= 0) {
      return "dead";
    }
    return "active";
  }

  findIndex(eid) {
    let index = 0;
    while (index < this.enemies.length) {
      if (this.enemies[index].eid === eid) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  get(eid) {
    const index = this.findIndex(eid);
    if (index < 0) {
      return null;
    }
    return this.enemies[index];
  }

  add(enemy) {
    if (this.enemies.length >= MAX_ENEMIES) {
      return false;
    }
    this.enemies.push(enemy);
    return true;
  }

  removeAt(index) {
    if (index < 0 || index >= this.enemies.length) {
      return false;
    }
    this.enemies.splice(index, 1);
    return true;
  }

  snapshot() {
    const copied = [];
    for (const enemy of this.enemies) {
      copied.push({
        eid: enemy.eid,
        etype: enemy.etype,
        hp: enemy.hp,
        maxHp: enemy.maxHp,
        atk: enemy.atk,
        wave: enemy.wave,
      });
    }
    return {
      wave: this.wave,
      hp: this.hp,
      atk: this.atk,
      score: this.score,
      coins: this.coins,
      enemies: copied,
      weapons: { ...this.weapons },
    };
  }

  restore(snap) {
    this.wave = snap.wave;
    this.hp = snap.hp;
    this.atk = snap.atk;
    this.score = snap.score;
    this.coins = snap.coins;
    this.weapons = { ...snap.weapons };
    const rebuilt = [];
    for (const row of snap.enemies) {
      const unit = new Enemy(row.eid, row.etype, 1, row.atk, row.wave);
      unit.hp = row.hp;
      unit.maxHp = row.maxHp;
      rebuilt.push(unit);
    }
    this.enemies = rebuilt;
  }
}

module.exports = {
  TYPES,
  TYPE_BASE,
  WEAPONS,
  MAX_ENEMIES,
  MAX_LEVEL,
  START_ATK,
  START_COINS,
  Enemy,
  Game,
};
