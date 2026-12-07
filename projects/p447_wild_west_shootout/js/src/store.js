"use strict";

class Fighter {
  constructor(ident, role, hp, ammo, power) {
    this.id = ident;
    this.role = role;
    this.hp = hp;
    this.ammo = ammo;
    this.power = power;
    this.score = 0;
  }

  row() {
    return [this.id, this.role, this.score, this.hp, this.ammo, this.power];
  }
}

class Game {
  constructor() {
    this.reset(0, "");
  }

  reset(capacity, mode) {
    this.active = capacity > 0;
    this.capacity = capacity;
    this.mode = mode;
    this.fighters = [];
    this.shots = 0;
    this.hits = 0;
    this.misses = 0;
    this.kills = 0;
    this.civilianHits = 0;
  }

  find(ident) {
    for (const fighter of this.fighters) {
      if (fighter.id === ident) {
        return fighter;
      }
    }
    return null;
  }

  insert(fighter) {
    if (!this.active || this.fighters.length >= this.capacity) {
      return false;
    }
    this.fighters.push(fighter);
    return true;
  }

  remove(ident) {
    for (let index = 0; index < this.fighters.length; index += 1) {
      if (this.fighters[index].id === ident) {
        this.fighters.splice(index, 1);
        return true;
      }
    }
    return false;
  }

  count() {
    return this.fighters.length;
  }

  roleCount(role) {
    let total = 0;
    for (const fighter of this.fighters) {
      if (fighter.role === role) {
        total += 1;
      }
    }
    return total;
  }
}

module.exports = { Fighter, Game };
