"use strict";

const MAX_STRUCTURES = 256;
const ARMY_LIMIT = 500000;
const BASE_TAX_GOLD = 10;
const BASE_HARVEST_FOOD = 5;

class Structure {
  constructor(sid, kind, goldCost, woodCost, stoneCost, income, buildTurn) {
    this.sid = sid;
    this.kind = kind;
    this.goldCost = goldCost;
    this.woodCost = woodCost;
    this.stoneCost = stoneCost;
    this.income = income;
    this.buildTurn = buildTurn;
  }

  totalCost() {
    return this.goldCost + this.woodCost + this.stoneCost;
  }
}

class State {
  constructor() {
    this.initialized = false;
    this.gold = 0;
    this.food = 0;
    this.wood = 0;
    this.stone = 0;
    this.turn = 0;
    this.army = 0;
    this.wins = 0;
    this.territories = 0;
    this.structures = [];
  }

  reset(gold, food, wood, stone) {
    this.initialized = true;
    this.gold = gold;
    this.food = food;
    this.wood = wood;
    this.stone = stone;
    this.turn = 0;
    this.army = 0;
    this.wins = 0;
    this.territories = 0;
    this.structures = [];
  }

  // Structures live in a flat array sorted by id after every insert, which
  // keeps every listing and query in canonical lexicographic order.
  count() {
    return this.structures.length;
  }

  indexOf(sid) {
    let low = 0;
    let high = this.structures.length - 1;
    while (low <= high) {
      const mid = low + Math.floor((high - low) / 2);
      const probe = this.structures[mid].sid;
      if (probe === sid) {
        return mid;
      }
      if (probe < sid) {
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }
    return -1;
  }

  has(sid) {
    return this.indexOf(sid) >= 0;
  }

  get(sid) {
    const position = this.indexOf(sid);
    return position >= 0 ? this.structures[position] : null;
  }

  insert(structure) {
    let position = 0;
    while (position < this.structures.length) {
      if (this.structures[position].sid > structure.sid) {
        break;
      }
      position += 1;
    }
    this.structures.splice(position, 0, structure);
  }

  orderedIds() {
    return this.structures.map((item) => item.sid);
  }

  atCapacity() {
    return this.structures.length >= MAX_STRUCTURES;
  }

  prestige() {
    let total = this.wins * 100;
    total += this.territories * 50;
    total += this.count() * 10;
    return total;
  }
}

module.exports = {
  MAX_STRUCTURES,
  ARMY_LIMIT,
  BASE_TAX_GOLD,
  BASE_HARVEST_FOOD,
  Structure,
  State,
};
