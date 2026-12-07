"use strict";

// Company state container, aggregate scans and snapshot cloning.

const { idiv } = require("./parser");

const MAX_EMPLOYEES = 64;
const MAX_SKUS = 64;
const LEVEL_CAP = 9;
const MARKET_UNIT = 5000;

class State {
  constructor() {
    this.initialized = false;
    this.cash = 0;
    this.capacity = 0;
    this.tick = 0;
    this.marketing = 0;
    this.profit = 0;
    this.revenue = 0;
    this.employees = new Map();
    this.skus = new Map();
  }

  reset(cash, capacity) {
    this.initialized = true;
    this.cash = cash;
    this.capacity = capacity;
    this.tick = 0;
    this.marketing = 0;
    this.profit = 0;
    this.revenue = 0;
    this.employees = new Map();
    this.skus = new Map();
  }

  level() {
    const tier = idiv(this.marketing, MARKET_UNIT);
    if (tier > LEVEL_CAP) {
      return LEVEL_CAP;
    }
    return tier;
  }

  stockTotal() {
    let total = 0;
    for (const rec of this.skus.values()) {
      total += rec.qty;
    }
    return total;
  }

  basisTotal() {
    let total = 0;
    for (const rec of this.skus.values()) {
      total += rec.basis;
    }
    return total;
  }

  payroll() {
    let total = 0;
    for (const rec of this.employees.values()) {
      total += rec.salary;
    }
    return total;
  }

  skuKeys() {
    return Array.from(this.skus.keys()).sort();
  }

  empIds() {
    return Array.from(this.employees.keys()).sort((left, right) => left - right);
  }

  clone() {
    const copy = new State();
    copy.initialized = this.initialized;
    copy.cash = this.cash;
    copy.capacity = this.capacity;
    copy.tick = this.tick;
    copy.marketing = this.marketing;
    copy.profit = this.profit;
    copy.revenue = this.revenue;
    for (const [key, rec] of this.employees) {
      copy.employees.set(key, Object.assign({}, rec));
    }
    for (const [key, rec] of this.skus) {
      copy.skus.set(key, Object.assign({}, rec));
    }
    return copy;
  }

  restore(other) {
    this.initialized = other.initialized;
    this.cash = other.cash;
    this.capacity = other.capacity;
    this.tick = other.tick;
    this.marketing = other.marketing;
    this.profit = other.profit;
    this.revenue = other.revenue;
    this.employees = new Map();
    for (const [key, rec] of other.employees) {
      this.employees.set(key, Object.assign({}, rec));
    }
    this.skus = new Map();
    for (const [key, rec] of other.skus) {
      this.skus.set(key, Object.assign({}, rec));
    }
  }
}

module.exports = { State, MAX_EMPLOYEES, MAX_SKUS, LEVEL_CAP, MARKET_UNIT };
