"use strict";

const MAX_TERRITORIES = 256;

class Territory {
  constructor(ident, region, segment, product, quota) {
    this.id = ident;
    this.region = region;
    this.segment = segment;
    this.product = product;
    this.quota = quota;
    this.rep = "UNASSIGNED";
    this.revenue = 0;
    this.customers = 0;
  }

  clone() {
    const copy = new Territory(this.id, this.region, this.segment, this.product, this.quota);
    copy.rep = this.rep;
    copy.revenue = this.revenue;
    copy.customers = this.customers;
    return copy;
  }

  attainment() {
    if (this.quota === 0) {
      return 0;
    }
    return Math.floor((this.revenue * 10000) / this.quota);
  }

  isAssigned() {
    return this.rep !== "UNASSIGNED";
  }

  touch(revenueDelta, customerDelta) {
    this.revenue += revenueDelta;
    this.customers += customerDelta;
    return [this.revenue, this.customers];
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  size() {
    return this.items.size;
  }

  get(ident) {
    return this.items.get(ident);
  }

  has(ident) {
    return this.items.has(ident);
  }

  insert(territory) {
    if (this.items.size >= MAX_TERRITORIES) {
      return false;
    }
    this.items.set(territory.id, territory);
    return true;
  }

  erase(ident) {
    const found = this.items.get(ident);
    if (found === undefined) {
      return null;
    }
    this.items.delete(ident);
    return found;
  }

  values() {
    return Array.from(this.items.values());
  }

  regions() {
    const seen = new Set();
    this.items.forEach((territory) => {
      seen.add(territory.region);
    });
    return seen;
  }
}

module.exports = { MAX_TERRITORIES, Territory, Store };
