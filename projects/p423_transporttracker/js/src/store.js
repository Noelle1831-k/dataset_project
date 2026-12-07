"use strict";

const MAX_VEHICLES = 200;
const MODES = ["bus", "train", "taxi"];

function makeVehicle(identifier, mode, line, capacity, xpos, ypos, fare) {
  return {
    id: identifier,
    mode,
    line,
    capacity,
    x: xpos,
    y: ypos,
    fare,
  };
}

class Store {
  constructor() {
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  isFull() {
    return this.items.size >= MAX_VEHICLES;
  }

  get(identifier) {
    return this.items.get(identifier);
  }

  contains(identifier) {
    return this.items.has(identifier);
  }

  add(vehicle) {
    if (this.isFull() || this.items.has(vehicle.id)) {
      return false;
    }
    this.items.set(vehicle.id, { ...vehicle });
    return true;
  }

  replace(vehicle) {
    if (!this.items.has(vehicle.id)) {
      return false;
    }
    this.items.set(vehicle.id, { ...vehicle });
    return true;
  }

  remove(identifier) {
    if (!this.items.has(identifier)) {
      return null;
    }
    const removed = this.items.get(identifier);
    this.items.delete(identifier);
    return { ...removed };
  }

  allItems() {
    const result = [];
    for (const vehicle of this.items.values()) {
      result.push({ ...vehicle });
    }
    return result;
  }

  sortedItems() {
    return this.allItems().sort((left, right) => {
      if (left.id < right.id) {
        return -1;
      }
      if (left.id > right.id) {
        return 1;
      }
      return 0;
    });
  }
}

module.exports = { MAX_VEHICLES, MODES, makeVehicle, Store };
