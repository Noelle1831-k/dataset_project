"use strict";

const BUILD_TYPES = ["farm", "mine", "barracks", "wall"];
const UNIT_TYPES = ["infantry", "archer", "cavalry"];
const BUILD_COST = {
  farm: [30, 20],
  mine: [20, 30],
  barracks: [50, 50],
  wall: [25, 40],
};
const UNIT_COST = {
  infantry: [10, 5],
  archer: [15, 8],
  cavalry: [25, 12],
};
const UNIT_POWER = { infantry: 3, archer: 4, cavalry: 7 };
const MAX_HISTORY = 64;

const TARGET_TABLE = [
  [1, "Rivermoor", 18, 120, 60],
  [2, "Stonehold", 34, 260, 110],
  [3, "Emberfield", 52, 410, 170],
  [4, "Northwatch", 70, 540, 230],
  [5, "GildedPass", 96, 720, 300],
  [6, "Ironvale", 128, 940, 380],
  [7, "Crownspire", 184, 1400, 520],
  [8, "SunkenReach", 58, 470, 190],
];

class Kingdom {
  constructor() {
    this.gold = 0;
    this.food = 0;
    this.wood = 0;
    this.tick = 0;
    this.buildings = {};
    this.army = {};
    this.targets = [];
    this.history = [];
    this.initialized = false;
    this.clear();
  }

  clear() {
    this.buildings = { farm: 0, mine: 0, barracks: 0, wall: 0 };
    this.army = { infantry: 0, archer: 0, cavalry: 0 };
    this.history = [];
    this.targets = [];
    for (const row of TARGET_TABLE) {
      this.targets.push({
        id: row[0],
        name: row[1],
        defense: row[2],
        loot: row[3],
        food: row[4],
        conquered: false,
      });
    }
  }

  reset(gold, food, wood) {
    this.gold = gold;
    this.food = food;
    this.wood = wood;
    this.tick = 0;
    this.clear();
    this.initialized = true;
  }

  armyTotal() {
    let total = 0;
    for (const unit of UNIT_TYPES) {
      total += this.army[unit];
    }
    return total;
  }

  armyCap() {
    return 20 + 12 * this.buildings.barracks;
  }

  combatPower() {
    let power = 0;
    for (const unit of UNIT_TYPES) {
      power += UNIT_POWER[unit] * this.army[unit];
    }
    return power;
  }

  wallDefense() {
    return 2 * this.buildings.wall;
  }

  buildingTotal() {
    let total = 0;
    for (const kind of BUILD_TYPES) {
      total += this.buildings[kind];
    }
    return total;
  }

  conqueredTotal() {
    let total = 0;
    for (const target of this.targets) {
      if (target.conquered) {
        total += 1;
      }
    }
    return total;
  }

  findTarget(targetId) {
    for (const target of this.targets) {
      if (target.id === targetId) {
        return target;
      }
    }
    return null;
  }

  snapshot() {
    const copy = {
      gold: this.gold,
      food: this.food,
      wood: this.wood,
      tick: this.tick,
      buildings: Object.assign({}, this.buildings),
      army: Object.assign({}, this.army),
      targets: [],
    };
    for (const target of this.targets) {
      copy.targets.push(Object.assign({}, target));
    }
    return copy;
  }

  restore(snapshot) {
    this.gold = snapshot.gold;
    this.food = snapshot.food;
    this.wood = snapshot.wood;
    this.tick = snapshot.tick;
    this.buildings = Object.assign({}, snapshot.buildings);
    this.army = Object.assign({}, snapshot.army);
    this.targets = [];
    for (const target of snapshot.targets) {
      this.targets.push(Object.assign({}, target));
    }
  }
}

module.exports = {
  BUILD_TYPES,
  UNIT_TYPES,
  BUILD_COST,
  UNIT_COST,
  UNIT_POWER,
  MAX_HISTORY,
  TARGET_TABLE,
  Kingdom,
};
