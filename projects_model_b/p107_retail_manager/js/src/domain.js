"use strict";

const MAX_CASH = 1000000000;
const MAX_CAPACITY = 100000;
const MAX_STAFF = 100;
const MAX_UNIT_VALUE = 100000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

class Product {
  constructor(sku, qty, cost, price) {
    this.sku = sku;
    this.qty = qty;
    this.cost = cost;
    this.price = price;
  }

  clone() {
    return new Product(this.sku, this.qty, this.cost, this.price);
  }
}

class StoreState {
  constructor(cash = 0, capacity = 0, staff = 0) {
    this.ready = false;
    this.cash = cash;
    this.capacity = capacity;
    this.staff = staff;
    this.day = 0;
    this.revenue = 0;
    this.expense = 0;
    this.unitsSold = 0;
    this.soldBySku = {};
  }

  clone() {
    const other = new StoreState(this.cash, this.capacity, this.staff);
    other.ready = this.ready;
    other.day = this.day;
    other.revenue = this.revenue;
    other.expense = this.expense;
    other.unitsSold = this.unitsSold;
    other.soldBySku = { ...this.soldBySku };
    return other;
  }

  profit() {
    return this.revenue - this.expense;
  }
}

function validSku(value) {
  return typeof value === "string" && /^[a-z0-9_]{1,16}$/.test(value);
}

function truncDiv(numerator, denominator) {
  if (denominator <= 0) return 0;
  if (numerator < 0) return -Math.floor(Math.abs(numerator) / denominator);
  return Math.floor(numerator / denominator);
}

module.exports = { DomainError, Product, StoreState, validSku, truncDiv, MAX_UNIT_VALUE };
