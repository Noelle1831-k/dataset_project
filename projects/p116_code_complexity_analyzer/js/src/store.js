"use strict";

const FIELD_NAMES = ["loc", "branches", "loops", "depth", "dupes"];

class Item {
  constructor(ident, name, loc, branches, loops, depth, dupes) {
    this.id = ident;
    this.name = name;
    this.loc = loc;
    this.branches = branches;
    this.loops = loops;
    this.depth = depth;
    this.dupes = dupes;
  }

  field(name) {
    if (name === "loc") {
      return this.loc;
    } else if (name === "branches") {
      return this.branches;
    } else if (name === "loops") {
      return this.loops;
    } else if (name === "depth") {
      return this.depth;
    } else if (name === "dupes") {
      return this.dupes;
    }
    return null;
  }

  setField(name, value) {
    if (name === "loc") {
      this.loc = value;
    } else if (name === "branches") {
      this.branches = value;
    } else if (name === "loops") {
      this.loops = value;
    } else if (name === "depth") {
      this.depth = value;
    } else if (name === "dupes") {
      this.dupes = value;
    } else {
      return false;
    }
    return true;
  }

  clone() {
    return new Item(this.id, this.name, this.loc, this.branches,
      this.loops, this.depth, this.dupes);
  }
}

class Store {
  constructor(capacity) {
    this.capacity = capacity === undefined ? 20000 : capacity;
    this.data = new Map();
  }

  get(ident) {
    const item = this.data.get(ident);
    return item === undefined ? null : item;
  }

  has(ident) {
    return this.data.has(ident);
  }

  put(item) {
    if (this.data.size >= this.capacity && !this.data.has(item.id)) {
      return false;
    }
    this.data.set(item.id, item);
    return true;
  }

  remove(ident) {
    if (!this.data.has(ident)) {
      return null;
    }
    const item = this.data.get(ident);
    this.data.delete(ident);
    return item;
  }

  size() {
    return this.data.size;
  }

  ids() {
    const keys = Array.from(this.data.keys());
    keys.sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
    return keys;
  }

  itemsSorted() {
    return this.ids().map((ident) => this.data.get(ident));
  }
}

function newStore() {
  return new Store(20000);
}

module.exports = { Item, Store, newStore, FIELD_NAMES };
