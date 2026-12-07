"use strict";

const CAPACITY = 256;

class Item {
  constructor(ident, name, loc, cx, dup, cov, style) {
    this.ident = ident;
    this.name = name;
    this.loc = loc;
    this.cx = cx;
    this.dup = dup;
    this.cov = cov;
    this.style = style;
  }

  copy() {
    return new Item(this.ident, this.name, this.loc, this.cx, this.dup, this.cov, this.style);
  }

  setField(field, value) {
    if (field === "loc") {
      this.loc = value;
    } else if (field === "cx") {
      this.cx = value;
    } else if (field === "dup") {
      this.dup = value;
    } else if (field === "cov") {
      this.cov = value;
    } else if (field === "style") {
      this.style = value;
    }
  }

  valueOf(field) {
    switch (field) {
      case "loc":
        return this.loc;
      case "cx":
        return this.cx;
      case "dup":
        return this.dup;
      case "cov":
        return this.cov;
      case "style":
        return this.style;
      default:
        return 0;
    }
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  size() {
    return this.items.size;
  }

  isFull() {
    return this.items.size >= CAPACITY;
  }

  has(ident) {
    return this.items.has(ident);
  }

  get(ident) {
    const item = this.items.get(ident);
    return item === undefined ? null : item;
  }

  insert(item) {
    if (this.items.size >= CAPACITY || this.items.has(item.ident)) {
      return false;
    }
    this.items.set(item.ident, item);
    return true;
  }

  erase(ident) {
    const item = this.items.get(ident);
    if (item === undefined) {
      return null;
    }
    this.items.delete(ident);
    return item;
  }

  allItems() {
    return Array.from(this.items.values());
  }

  sortedIds() {
    return Array.from(this.items.keys()).sort();
  }
}

module.exports = { CAPACITY, Item, Store };
