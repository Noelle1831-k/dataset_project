"use strict";

const CATEGORY_FACTORS = {
  grocery: 12,
  electronics: 8,
  apparel: 10,
  other: 10
};
const DEFAULT_CATEGORY = "other";

function hasOwn(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function categoryFactor(category) {
  if (hasOwn(CATEGORY_FACTORS, category)) {
    return CATEGORY_FACTORS[category];
  }
  return CATEGORY_FACTORS[DEFAULT_CATEGORY];
}

class Product {
  constructor(sku, name, price, cost, stock, category) {
    this.sku = sku;
    this.name = name;
    this.price = price;
    this.cost = cost;
    this.stock = stock;
    this.category = hasOwn(CATEGORY_FACTORS, category) ? category : DEFAULT_CATEGORY;
    this.sold = 0;
    this.revenue = 0;
  }

  clone() {
    const copy = new Product(this.sku, this.name, this.price, this.cost,
      this.stock, this.category);
    copy.sold = this.sold;
    copy.revenue = this.revenue;
    return copy;
  }
}

class Store {
  constructor(cash, capacity) {
    this.cash = cash;
    this.capacity = capacity;
    this.turn = 0;
    this.awareness = 0;
    this.products = new Map();
    this.overheadPaid = 0;
    this.marketingSpent = 0;
  }

  totalStock() {
    let total = 0;
    for (const product of this.products.values()) {
      total += product.stock;
    }
    return total;
  }

  freeCapacity() {
    return this.capacity - this.totalStock();
  }

  find(sku) {
    return this.products.get(sku);
  }

  add(product) {
    this.products.set(product.sku, product);
  }

  snapshot() {
    const copy = new Store(this.cash, this.capacity);
    copy.turn = this.turn;
    copy.awareness = this.awareness;
    copy.overheadPaid = this.overheadPaid;
    copy.marketingSpent = this.marketingSpent;
    for (const [sku, product] of this.products) {
      copy.products.set(sku, product.clone());
    }
    return copy;
  }

  restore(other) {
    this.cash = other.cash;
    this.capacity = other.capacity;
    this.turn = other.turn;
    this.awareness = other.awareness;
    this.overheadPaid = other.overheadPaid;
    this.marketingSpent = other.marketingSpent;
    this.products = new Map();
    for (const [sku, product] of other.products) {
      this.products.set(sku, product.clone());
    }
  }
}

module.exports = {
  CATEGORY_FACTORS, DEFAULT_CATEGORY, categoryFactor, Product, Store
};
