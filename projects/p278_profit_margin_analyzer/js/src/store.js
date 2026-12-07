"use strict";

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(numerator) / Math.abs(denominator));
  if ((numerator < 0) !== (denominator < 0)) {
    return -magnitude;
  }
  return magnitude;
}

function marginBp(revenue, cost) {
  const profit = revenue - cost;
  return truncDiv(profit * 10000, revenue);
}

class Product {
  constructor(pid, name, revenue, cost, category) {
    this.pid = pid;
    this.name = name;
    this.revenue = revenue;
    this.cost = cost;
    this.category = category;
  }

  profit() {
    return this.revenue - this.cost;
  }

  margin() {
    return marginBp(this.revenue, this.cost);
  }

  snapshot() {
    return [this.pid, this.name, this.revenue, this.cost, this.category];
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  get(pid) {
    return this.items.has(pid) ? this.items.get(pid) : null;
  }

  add(product) {
    if (this.items.has(product.pid)) {
      return false;
    }
    this.items.set(product.pid, product);
    return true;
  }

  remove(pid) {
    if (!this.items.has(pid)) {
      return null;
    }
    const product = this.items.get(pid);
    this.items.delete(pid);
    return product;
  }

  replace(snapshot) {
    const [pid, name, revenue, cost, category] = snapshot;
    this.items.set(pid, new Product(pid, name, revenue, cost, category));
  }

  restore(snapshot) {
    this.replace(snapshot);
  }

  values() {
    return Array.from(this.items.values());
  }
}

module.exports = { truncDiv, marginBp, Product, Store };
