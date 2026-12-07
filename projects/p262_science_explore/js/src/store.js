"use strict";

class Item {
  constructor(ident, field, cost, quality, runs = 0, last = 0) {
    this.id = ident;
    this.field = field;
    this.cost = cost;
    this.quality = quality;
    this.runs = runs;
    this.last = last;
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.history = [];
  }

  get(ident) {
    return this.items.get(ident);
  }

  add(item) {
    if (this.items.has(item.id)) {
      return false;
    }
    this.items.set(item.id, item);
    return true;
  }

  remove(ident) {
    if (!this.items.has(ident)) {
      return false;
    }
    this.items.delete(ident);
    return true;
  }
}

module.exports = { Item, Store };
