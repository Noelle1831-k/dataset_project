"use strict";
// Entity container, capacity guard and lookup indexing.
const CAPACITY = 2048;

class Receipt {
  constructor(rid, date, merchant, amount, category) {
    this.rid = rid;
    this.date = date;
    this.merchant = merchant;
    this.amount = amount;
    this.category = category;
  }

  clone() {
    return new Receipt(this.rid, this.date, this.merchant, this.amount, this.category);
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  full() {
    return this.items.size >= CAPACITY;
  }

  has(rid) {
    return this.items.has(rid);
  }

  get(rid) {
    return this.items.has(rid) ? this.items.get(rid) : null;
  }

  insertNew(rid, date, merchant, amount, category) {
    const receipt = new Receipt(rid, date, merchant, amount, category);
    this.items.set(rid, receipt);
    return receipt;
  }

  restore(snapshot) {
    if (!this.items.has(snapshot.rid) && !this.full()) {
      this.items.set(snapshot.rid, snapshot.clone());
    }
  }

  remove(rid) {
    if (!this.items.has(rid)) {
      return null;
    }
    const gone = this.items.get(rid);
    this.items.delete(rid);
    return gone;
  }

  ids() {
    return Array.from(this.items.keys()).sort();
  }

  allItems() {
    return this.ids().map((rid) => this.items.get(rid));
  }
}

module.exports = { Store, Receipt, CAPACITY };
