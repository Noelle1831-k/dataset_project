"use strict";

const MAX_ITEM_NAME = 24;
const MIN_CAPACITY = 1;
const MAX_CAPACITY = 100000;

class Item {
  constructor(itemId, name, sets, reps, load) {
    this.itemId = itemId;
    this.name = name;
    this.sets = sets;
    this.reps = reps;
    this.load = load;
  }

  volume() {
    return this.sets * this.reps;
  }

  tonnage() {
    return this.sets * this.reps * this.load;
  }

  cost() {
    return Math.floor((this.sets * this.reps * (50 + this.load)) / 100);
  }

  copyPayload() {
    return { name: this.name, sets: this.sets, reps: this.reps, load: this.load };
  }

  render() {
    return "ITEM " + this.itemId + " " + this.name + " " + this.sets + " " +
      this.reps + " " + this.load + " " + this.cost();
  }
}

class Store {
  constructor() {
    this.ready = false;
    this.athlete = "";
    this.sport = "";
    this.capacity = 0;
    this.nextId = 1;
    this.items = [];
  }

  reset(athlete, sport, capacity) {
    this.ready = true;
    this.athlete = athlete;
    this.sport = sport;
    this.capacity = capacity;
    this.nextId = 1;
    this.items = [];
  }

  find(itemId) {
    for (let index = 0; index < this.items.length; index += 1) {
      if (this.items[index].itemId === itemId) {
        return this.items[index];
      }
    }
    return null;
  }

  indexOf(itemId) {
    let pos = 0;
    while (pos < this.items.length) {
      if (this.items[pos].itemId === itemId) {
        return pos;
      }
      pos += 1;
    }
    return -1;
  }

  insert(item) {
    let pos = 0;
    while (pos < this.items.length && this.items[pos].itemId < item.itemId) {
      pos += 1;
    }
    this.items.splice(pos, 0, item);
    if (item.itemId >= this.nextId) {
      this.nextId = item.itemId + 1;
    }
  }

  removeAt(pos) {
    const removed = this.items.splice(pos, 1);
    return removed[0];
  }

  usedCost() {
    let total = 0;
    for (let index = 0; index < this.items.length; index += 1) {
      total += this.items[index].cost();
    }
    return total;
  }
}

module.exports = { MAX_ITEM_NAME, MIN_CAPACITY, MAX_CAPACITY, Item, Store };
