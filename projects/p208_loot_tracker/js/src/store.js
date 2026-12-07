"use strict";

const MAX_ITEMS = 4096;
const MAX_QTY = 9999;
const MAX_VALUE = 999999;
const MAX_EXPIRES = 99999;

class Item {
  constructor(itemId, name, cat, qty, value, expires) {
    this.itemId = itemId;
    this.name = name;
    this.cat = cat;
    this.qty = qty;
    this.value = value;
    this.expires = expires;
  }

  total() {
    return this.qty * this.value;
  }

  status() {
    return this.expires > 0 ? "ACTIVE" : "EXPIRED";
  }

  copy() {
    return new Item(this.itemId, this.name, this.cat, this.qty, this.value, this.expires);
  }

  fields() {
    return [this.itemId, this.name, this.cat, this.qty, this.value, this.expires];
  }
}

class Store {
  constructor() {
    this.items = {};
    this.revision = 0;
  }

  clear() {
    this.items = {};
    this.revision = 0;
  }

  size() {
    return this.ids().length;
  }

  atCapacity() {
    return this.size() >= MAX_ITEMS;
  }

  has(itemId) {
    return Object.prototype.hasOwnProperty.call(this.items, String(itemId));
  }

  get(itemId) {
    if (!this.has(itemId)) {
      return undefined;
    }
    return this.items[String(itemId)];
  }

  put(item) {
    this.items[String(item.itemId)] = item;
    this.revision += 1;
  }

  drop(itemId) {
    if (this.has(itemId)) {
      delete this.items[String(itemId)];
      this.revision += 1;
    }
  }

  ids() {
    const out = Object.keys(this.items).map((key) => parseInt(key, 10));
    out.sort((a, b) => a - b);
    return out;
  }

  allItems() {
    const out = [];
    const keys = this.ids();
    for (let i = 0; i < keys.length; i += 1) {
      out.push(this.items[String(keys[i])]);
    }
    return out;
  }

  snapshot(itemId) {
    const item = this.get(itemId);
    return item === undefined ? undefined : item.copy();
  }

  totalValue() {
    let acc = 0;
    const list = this.allItems();
    for (let i = 0; i < list.length; i += 1) {
      acc += list[i].total();
    }
    return acc;
  }

  totalQty() {
    let acc = 0;
    const list = this.allItems();
    for (let i = 0; i < list.length; i += 1) {
      acc += list[i].qty;
    }
    return acc;
  }

  countExpired() {
    let n = 0;
    const list = this.allItems();
    for (let i = 0; i < list.length; i += 1) {
      if (list[i].expires === 0) {
        n += 1;
      }
    }
    return n;
  }
}

module.exports = { Item, Store, MAX_ITEMS, MAX_QTY, MAX_VALUE, MAX_EXPIRES };
