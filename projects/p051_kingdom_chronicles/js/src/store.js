"use strict";

class Kingdom {
  constructor(kid, gold, food, wood, stone) {
    this.kid = kid;
    this.gold = gold;
    this.food = food;
    this.wood = wood;
    this.stone = stone;
    this.turn = 0;
    this.territory = 1;
    this.farms = 0;
    this.mines = 0;
    this.lumberyards = 0;
    this.barracks = 0;
    this.walls = 0;
    this.infantry = 0;
    this.archer = 0;
    this.cavalry = 0;
    this.agriculture = 0;
    this.metallurgy = 0;
    this.logistics = 0;
  }

  army() {
    return this.infantry + this.archer + this.cavalry;
  }

  buildings() {
    return this.farms + this.mines + this.lumberyards + this.barracks + this.walls;
  }

  techs() {
    return this.agriculture + this.metallurgy + this.logistics;
  }

  armyCap() {
    return 20 + 10 * this.barracks + 5 * this.walls + 5 * this.logistics;
  }

  clone() {
    const other = new Kingdom(this.kid, this.gold, this.food, this.wood, this.stone);
    other.turn = this.turn;
    other.territory = this.territory;
    other.farms = this.farms;
    other.mines = this.mines;
    other.lumberyards = this.lumberyards;
    other.barracks = this.barracks;
    other.walls = this.walls;
    other.infantry = this.infantry;
    other.archer = this.archer;
    other.cavalry = this.cavalry;
    other.agriculture = this.agriculture;
    other.metallurgy = this.metallurgy;
    other.logistics = this.logistics;
    return other;
  }

  buildingCount(name) {
    if (name === "farm") {
      return this.farms;
    }
    if (name === "mine") {
      return this.mines;
    }
    if (name === "lumberyard") {
      return this.lumberyards;
    }
    if (name === "barracks") {
      return this.barracks;
    }
    if (name === "wall") {
      return this.walls;
    }
    return 0;
  }

  addBuilding(name, qty) {
    if (name === "farm") {
      this.farms += qty;
    } else if (name === "mine") {
      this.mines += qty;
    } else if (name === "lumberyard") {
      this.lumberyards += qty;
    } else if (name === "barracks") {
      this.barracks += qty;
    } else if (name === "wall") {
      this.walls += qty;
    }
  }

  unitCount(name) {
    if (name === "infantry") {
      return this.infantry;
    }
    if (name === "archer") {
      return this.archer;
    }
    if (name === "cavalry") {
      return this.cavalry;
    }
    return 0;
  }

  addUnits(name, qty) {
    if (name === "infantry") {
      this.infantry += qty;
    } else if (name === "archer") {
      this.archer += qty;
    } else if (name === "cavalry") {
      this.cavalry += qty;
    }
  }

  removeUnits(name, qty) {
    if (qty <= 0) {
      return 0;
    }
    let take = qty;
    const have = this.unitCount(name);
    if (take > have) {
      take = have;
    }
    if (name === "infantry") {
      this.infantry -= take;
    } else if (name === "archer") {
      this.archer -= take;
    } else if (name === "cavalry") {
      this.cavalry -= take;
    }
    return take;
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.order = [];
  }

  has(kid) {
    return this.items.has(kid);
  }

  get(kid) {
    if (!this.items.has(kid)) {
      return null;
    }
    return this.items.get(kid);
  }

  count() {
    return this.order.length;
  }

  add(kingdom) {
    if (this.items.has(kingdom.kid)) {
      return false;
    }
    this.items.set(kingdom.kid, kingdom);
    this.order.push(kingdom.kid);
    return true;
  }

  remove(kid) {
    if (!this.items.has(kid)) {
      return false;
    }
    this.items.delete(kid);
    const index = this.order.indexOf(kid);
    this.order.splice(index, 1);
    return true;
  }

  all() {
    const result = [];
    for (let i = 0; i < this.order.length; i += 1) {
      result.push(this.items.get(this.order[i]));
    }
    return result;
  }

  snapshot() {
    const order = this.order.slice();
    const realms = [];
    for (let i = 0; i < order.length; i += 1) {
      realms.push(this.items.get(order[i]).clone());
    }
    return { order, realms };
  }

  restore(snap) {
    this.items = new Map();
    this.order = [];
    for (let i = 0; i < snap.realms.length; i += 1) {
      const copier = snap.realms[i].clone();
      this.items.set(copier.kid, copier);
    }
    this.order = snap.order.slice();
  }
}

module.exports = { Kingdom, Store };
