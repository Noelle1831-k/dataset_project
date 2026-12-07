"use strict";

// World container, creature records and indexed lookup.

class Creature {
  constructor(cid, name, parts, color, pattern) {
    this.cid = cid;
    this.name = name;
    this.parts = parts;
    this.color = color;
    this.pattern = pattern;
    this.cost = 0;
    this.power = 0;
    this.agility = 0;
    this.charm = 0;
    this.total = 0;
  }
}

class World {
  constructor() {
    this.initialized = false;
    this.capacity = 0;
    this.budget = 0;
    this.totalCost = 0;
    this.items = {};
    this.size = 0;
    this.history = [];
  }

  reset(capacity, budget) {
    this.initialized = true;
    this.capacity = capacity;
    this.budget = budget;
    this.totalCost = 0;
    this.items = {};
    this.size = 0;
    this.history = [];
  }

  find(cid) {
    if (Object.prototype.hasOwnProperty.call(this.items, cid)) {
      return this.items[cid];
    }
    return undefined;
  }

  count() {
    return this.size;
  }

  freeBudget() {
    return this.budget - this.totalCost;
  }

  isFull() {
    return this.size >= this.capacity;
  }

  insert(creature) {
    if (this.find(creature.cid) === undefined) {
      this.size += 1;
    }
    this.items[creature.cid] = creature;
    this.totalCost += creature.cost;
  }

  remove(cid) {
    const creature = this.find(cid);
    if (creature === undefined) {
      return undefined;
    }
    delete this.items[cid];
    this.size -= 1;
    this.totalCost -= creature.cost;
    return creature;
  }

  orderedIds() {
    return Object.keys(this.items).sort();
  }

  allCreatures() {
    const out = [];
    for (const cid of this.orderedIds()) {
      out.push(this.items[cid]);
    }
    return out;
  }

  sumOf(metric) {
    let total = 0;
    for (const cid of Object.keys(this.items)) {
      const creature = this.items[cid];
      total += creature[metric];
    }
    return total;
  }
}

module.exports = { Creature, World };
