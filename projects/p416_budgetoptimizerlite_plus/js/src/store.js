"use strict";

const MAX_ITEMS = 1024;
const MAX_LIMITS = 64;

class Entity {
  constructor(eid, kind, cat, amount, day) {
    this.eid = eid;
    this.kind = kind;
    this.cat = cat;
    this.amount = amount;
    this.day = day;
  }

  clone() {
    return new Entity(this.eid, this.kind, this.cat, this.amount, this.day);
  }

  line() {
    return this.eid + " " + this.kind + " " + this.cat + " " + this.amount + " " + this.day;
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.limits = new Map();
    this.history = [];
  }

  find(eid) {
    return this.items.get(eid);
  }

  count() {
    return this.items.size;
  }

  canAdd() {
    return this.items.size < MAX_ITEMS;
  }

  insert(ent) {
    if (this.items.size >= MAX_ITEMS) {
      return false;
    }
    this.items.set(ent.eid, ent);
    return true;
  }

  remove(eid) {
    const ent = this.items.get(eid);
    if (ent === undefined) {
      return null;
    }
    this.items.delete(eid);
    return ent;
  }

  limitOf(cat) {
    const value = this.limits.get(cat);
    return value === undefined ? 0 : value;
  }

  setLimit(cat, cents) {
    if (cents === 0) {
      this.limits.delete(cat);
      return true;
    }
    if (this.limits.size >= MAX_LIMITS && !this.limits.has(cat)) {
      return false;
    }
    this.limits.set(cat, cents);
    return true;
  }

  categories() {
    const names = [];
    for (const ent of this.items.values()) {
      if (ent.kind === "exp" && names.indexOf(ent.cat) < 0) {
        names.push(ent.cat);
      }
    }
    names.sort();
    return names;
  }
}

module.exports = { MAX_ITEMS, MAX_LIMITS, Entity, Store };
