"use strict";

const { ROLES } = require("./parser");

class ClassRec {
  constructor(ident, role, power, cost, synergy) {
    this.id = ident;
    this.role = role;
    this.power = power;
    this.cost = cost;
    this.synergy = synergy;
  }
  copy() {
    return new ClassRec(this.id, this.role, this.power, this.cost, this.synergy);
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }
  get(ident) { return this.items.has(ident) ? this.items.get(ident) : null; }
  put(rec) { this.items.set(rec.id, rec); }
  remove(ident) { this.items.delete(ident); }
  count() { return this.items.size; }
  ordered() {
    const result = Array.from(this.items.values());
    result.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
    return result;
  }
}

function roleCounts(items) {
  const counts = {};
  for (const role of ROLES) { counts[role] = 0; }
  for (const rec of items) { counts[rec.role] += 1; }
  return counts;
}

module.exports = { ClassRec, Store, roleCounts };
