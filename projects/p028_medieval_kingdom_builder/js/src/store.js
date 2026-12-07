"use strict";

const { TYPES } = require("./parser");

const COST = {
  castle: [40, 0, 30],
  farm: [10, 0, 5],
  market: [20, 0, 10],
  mine: [25, 5, 0],
  barracks: [15, 10, 5],
};

const YIELD = {
  castle: [0, 0, 0, 6, 4, 0],
  farm: [0, 8, 0, 0, 0, 0],
  market: [7, 0, 0, 0, 0, 0],
  mine: [0, 0, 6, 0, 0, 0],
  barracks: [0, 0, 0, 0, 0, 3],
};

const MAX_LEVEL = 5;
const MAX_BUILDINGS = 64;

class Building {
  constructor(name, kind, level, invGold, invFood, invStone) {
    this.name = name;
    this.kind = kind;
    this.level = level;
    this.invGold = invGold;
    this.invFood = invFood;
    this.invStone = invStone;
  }

  invested() {
    return [this.invGold, this.invFood, this.invStone];
  }
}

class Kingdom {
  constructor(gold, food, stone) {
    this.gold = gold;
    this.food = food;
    this.stone = stone;
    this.prestige = 0;
    this.defense = 0;
    this.army = 0;
    this.tick = 0;
    this.buildings = [];
    this.history = [];
  }

  find(name) {
    for (let i = 0; i < this.buildings.length; i += 1) {
      if (this.buildings[i].name === name) {
        return i;
      }
    }
    return -1;
  }

  add(building) {
    if (this.buildings.length >= MAX_BUILDINGS) {
      return false;
    }
    this.buildings.push(building);
    return true;
  }

  removeAt(index) {
    return this.buildings.splice(index, 1)[0];
  }

  levelTotal() {
    let total = 0;
    for (const building of this.buildings) {
      total += building.level;
    }
    return total;
  }

  countKind(kind) {
    let count = 0;
    for (const building of this.buildings) {
      if (building.kind === kind) {
        count += 1;
      }
    }
    return count;
  }

  byKind(kind) {
    return this.buildings.filter((building) => building.kind === kind);
  }
}

function kindOrder(kind) {
  for (let i = 0; i < TYPES.length; i += 1) {
    if (TYPES[i] === kind) {
      return i;
    }
  }
  return TYPES.length;
}

module.exports = {
  COST,
  YIELD,
  MAX_LEVEL,
  MAX_BUILDINGS,
  Building,
  Kingdom,
  kindOrder,
};
