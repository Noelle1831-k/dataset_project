"use strict";

// Offer container with id indexing, guards and integer pricing.

const MAX_OFFERS = 4096;
const COUPON_CAP = 9000;

class Offer {
  constructor(oid, product, retailer, base, ship, coupon, stock, rating) {
    this.oid = oid;
    this.product = product;
    this.retailer = retailer;
    this.base = base;
    this.ship = ship;
    this.coupon = coupon;
    this.stock = stock;
    this.rating = rating;
  }

  discounted() {
    return this.base - Math.floor((this.base * this.coupon) / 10000);
  }

  total() {
    return this.discounted() + this.ship;
  }

  buyable() {
    return this.stock > 0;
  }
}

class Store {
  constructor(capacity) {
    this.capacity = capacity === undefined ? MAX_OFFERS : capacity;
    this.items = new Map();
    this.order = [];
  }

  size() {
    return this.order.length;
  }

  full() {
    return this.order.length >= this.capacity;
  }

  get(oid) {
    if (this.items.has(oid)) {
      return this.items.get(oid);
    }
    return null;
  }

  put(offer) {
    if (this.items.has(offer.oid)) {
      return false;
    }
    if (this.full()) {
      return false;
    }
    this.items.set(offer.oid, offer);
    this.order.push(offer.oid);
    return true;
  }

  remove(oid) {
    if (!this.items.has(oid)) {
      return null;
    }
    const offer = this.items.get(oid);
    this.items.delete(oid);
    const trimmed = [];
    for (const key of this.order) {
      if (key !== oid) {
        trimmed.push(key);
      }
    }
    this.order = trimmed;
    return offer;
  }

  all() {
    const rows = [];
    for (const key of this.order) {
      const offer = this.items.get(key);
      if (offer !== undefined && offer !== null) {
        rows.push(offer);
      }
    }
    return rows;
  }

  byProduct(product) {
    const rows = [];
    for (const offer of this.all()) {
      if (offer.product === product) {
        rows.push(offer);
      }
    }
    return rows;
  }

  buyableByProduct(product) {
    const rows = [];
    for (const offer of this.all()) {
      if (offer.product === product && offer.buyable()) {
        rows.push(offer);
      }
    }
    return rows;
  }
}

module.exports = { MAX_OFFERS, COUPON_CAP, Offer, Store };
