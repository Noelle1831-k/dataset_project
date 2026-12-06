"use strict";

const parser = require("./parser");
const MAX_ITEMS = 32;
const MAX_HISTORY = 64;

class Territory {
  constructor(tid, name, terrain, power, loyalty) {
    this.tid = tid;
    this.name = name;
    this.terrain = terrain;
    this.power = power;
    this.loyalty = loyalty;
  }
}

class Store {
  constructor(gold = 0, food = 0) {
    this.gold = gold;
    this.food = food;
    this.items = [];
    this.history = [];
  }

  find(tid) {
    for (const item of this.items) {
      if (item.tid === tid) {
        return item;
      }
    }
    return null;
  }

  add(territory) {
    this.items.push(territory);
  }

  remove(tid) {
    for (let index = 0; index < this.items.length; index += 1) {
      if (this.items[index].tid === tid) {
        const removed = this.items[index];
        this.items.splice(index, 1);
        return removed;
      }
    }
    return null;
  }

  count() {
    return this.items.length;
  }

  snapshot() {
    const rows = this.items.map((item) => [
      item.tid, item.name, item.terrain, item.power, item.loyalty
    ]);
    return { gold: this.gold, food: this.food, rows };
  }

  restore(snapshot) {
    this.gold = snapshot.gold;
    this.food = snapshot.food;
    this.items = snapshot.rows.map((row) => new Territory(
      row[0], row[1], row[2], row[3], row[4]
    ));
  }

  territoryScore(item) {
    return parser.territoryScore(item.power, item.loyalty, item.terrain);
  }
}

module.exports = { MAX_ITEMS, MAX_HISTORY, Territory, Store };
